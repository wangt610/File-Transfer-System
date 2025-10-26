#include "service.hpp"
string path = "/home/wangt/项目/File Transfer System/filepath/";
Service *Service::instance()
{
    static Service s1;
    return &s1;
}

Service::Service()
{
    // DL=1,ZC,CK,XZ,SC,DELETE,EXIT
    _msghandler.insert({DL, std::bind(&Service::Login, this, _1, _2, _3)});
    _msghandler.insert({ZC, std::bind(&Service::Resgister, this, _1, _2, _3)});
    _msghandler.insert({CK, std::bind(&Service::Show_Files, this, _1, _2, _3)});
    _msghandler.insert({XZ, std::bind(&Service::Dowload_file, this, _1, _2, _3)});
    _msghandler.insert({SC, std::bind(&Service::Upload_file, this, _1, _2, _3)});
    _msghandler.insert({RC, std::bind(&Service::recv_data, this, _1, _2, _3)});
    _msghandler.insert({DELETE, std::bind(&Service::rm_files, this, _1, _2, _3)});
}

void Service::Login(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string account = js["id"];
    string passwd = js["passwd"];
    User user = this->getusermodel().query(account);
    if (user.get_user_password() == passwd)
    {
        json response;
        response["state"] = "ok";
        response["name"] = user.get_user_name();
        this->_user = user;
        conn->send(response.dump());
    }
    else
    {
        json response;
        response["state"] = "error";
        conn->send(response.dump());
    }
}

void Service::Resgister(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string account = js["id"];
    string name = js["name"];
    string passwd = js["passwd"];
    User user;
    user.set_user_id(account);
    user.set_user_name(name);
    user.set_user_password(passwd);
    bool s = this->getusermodel().insert(user);
    if (s)
    {
        json response;
        response["state"] = "ok";
        response["name"] = user.get_user_name();
        this->_user = user;
        this->CreateFilePath(user.get_user_id());
        conn->send(response.dump());
    }
    else
    {
        json response;
        response["state"] = "error";
        conn->send(response.dump());
    }
}

void Service::Show_Files(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string file = path + this->_user.get_user_id();
    DIR *pdir = opendir(file.c_str());
    cout << file << endl;
    if (pdir == nullptr)
    {
        json response;
        response["state"] = "error";
        conn->send(response.dump());
        return;
    }
    json response;
    json j1 = json::array();
    json j2 = json::array();
    struct dirent *s = nullptr;
    int n = 0, m = 0;
    while ((s = readdir(pdir)) != nullptr)
    {
        if (strncmp(s->d_name, ".", 1) == 0)
        {
            continue;
        }
        if (s->d_type == DT_DIR)
        {
            json tmp1;
            // 目录文件
            m++;
            tmp1["filename"] = s->d_name;
            j1.push_back(tmp1);
        }
        else
        {
            json tmp2;
            n++;
            tmp2["filename"] = s->d_name;
            j2.push_back(tmp2);
        }
    }
    closedir(pdir);
    response["mdir"] = j1;
    response["ndir"] = j2;
    response["nfile"] = n;
    response["mfile"] = m;
    response["state"] = "ok";
    conn->send(response.dump());
}

void Service::Dowload_file(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    // string filename=js["filename"];
    string state = js["status"];
    if (state == "start")
    {
        string file = path + this->_user.get_user_id() + "/" + js["filename"].get<string>();
        struct stat st;
        if (stat(file.c_str(), &st) == -1)
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        if (!S_ISREG(st.st_mode))
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        int filesize = st.st_size;
        fd = open(file.c_str(), O_RDONLY);
        if (fd == -1)
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        json response;
        response["state"] = "ok";
        response["filesize"] = filesize;
        conn->send(response.dump());
    }
    else if (state == "stop")
    {
        cout << "客户端终止下载" << endl;
        close(fd);
        fd = -1;
    }
    else
    {
        while (true)
        {
            char data[1024] = {0};
            if (fd == -1)
            {
                cout << "文件未打开" << endl;
                // 保留
                return;
            }
            int num = read(fd, data, 1024);
            if (num <= 0)
            {
                cout << "发送完成，或者停止!" << endl;
                return;
            }
            json response;
            response["note"] = data;
            conn->send(response.dump());
        }
    }
}

void Service::Upload_file(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string file = path + this->_user.get_user_id() + "/" + js["filename"].get<string>();
    int fd = open(file.c_str(), O_CREAT | O_WRONLY | O_APPEND, 0777);
    if (fd == -1)
    {
        cout << "文件创建失败" << endl;
        close(fd);
        return;
    }
    cout << "开始下载：" << endl;
}

void Service::recv_data(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string file = path + this->_user.get_user_id() + "/" + js["filename"].get<string>();
    int fd = open(file.c_str(), O_CREAT | O_WRONLY | O_APPEND, 0777);
    if (fd == -1)
    {
        cout << "文件创建失败" << endl;
        close(fd);
        return;
    }
    int filesize = js["filesize"];
    int cursize = 0;
    string note = js["note"];
    write(fd, note.c_str(), note.size());
    close(fd);
}

void Service::rm_files(const TcpConnectionPtr &conn, json &js, Timestamp)
{
    string state = js["status"];
    if (state == "start")
    {
        string file = path + this->_user.get_user_id() + "/" + js["filename"].get<string>();
        struct stat st;
        if (stat(file.c_str(), &st) == -1)
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        if (!S_ISREG(st.st_mode))
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        int filesize = st.st_size;
        fd = open(file.c_str(), O_RDONLY);
        if (fd == -1)
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
        json response;
        response["state"] = "ok";
        response["filesize"] = filesize;
        conn->send(response.dump());
    }
    else if (state == "stop")
    {
        cout << "客户端终止删除" << endl;
        close(fd);
        fd = -1;
    }
    else
    {
        string file = path + this->_user.get_user_id() + "/" + js["filename"].get<string>();
        int r=remove(file.c_str());
        if (r == -1)
        {
            json response;
            response["state"] = "error";
            conn->send(response.dump());
            return;
        }
         json response;
        response["state"] = "ok";
        conn->send(response.dump());
    }
}

bool Service::CreateFilePath(const string &id)
{
    string filepath = path + id;
    if (mkdir(filepath.c_str(), 0775) == -1)
    {
        return false;
    }
    return true;
}

bool Service::DelFilePath(const string &id)
{
    string filepath = path + id;
    if (rmdir(filepath.c_str()) == -1)
    {
        return false;
    }
    return true;
}

Usermodel Service::getusermodel() const
{
    return this->_usermodel;
}
