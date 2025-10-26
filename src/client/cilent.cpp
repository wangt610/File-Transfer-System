#include "cilent.hpp"

Client::Client(string ip, short port) : m_ip(ip), m_port(port)
{
    m_sockfd = -1;
    if (!sock_init())
    {
        cout << "connect error" << endl;
        return;
    }
    menu();
}

Client::~Client()
{
    close(m_sockfd);
}

bool Client::sock_init()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        cerr << "sock init err" << endl;
        exit(-1);
        return false;
    }
    struct sockaddr_in saddr;
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_addr.s_addr = inet_addr(m_ip.c_str());
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(m_port);
    int c = connect(sockfd, (struct sockaddr *)&saddr, sizeof(saddr));
    if (c == -1)
    {
        cerr << "connect err" << endl;
        exit(-1);
        return false;
    }
    m_sockfd = sockfd;
    return true;
}

void Client::menu()
{
    while (1)
    {
        cout << "---------------------------" << endl;
        cout << "----1.登录 2.注册 3.退出----" << endl;
        cout << "---------------------------" << endl;
        int choice;
        cin >> choice;
        if (choice == 3)
            break;
        switch (choice)
        {
        case 1:
            Login();
            break;
        case 2:
            Res();
            break;
        default:
            break;
        }
    }
}

void Client::suss_menu(json &js)
{
    while (1)
    {
        cout << "------" << js["name"] << "-----------------------------" << endl;
        cout << "----1.查看 2.上传 3.下载 4.删除文件 5.退出----" << endl;
        cout << "--------------------------------------------" << endl;
        int choice;
        cin >> choice;
        if (choice == 5)
            break;
        switch (choice)
        {
        case 1:
            Show_File();
            break;
        case 2:
            Upload_file();
            break;
        case 3:
            Dowload_file();
            break;
        case 4:
            rm_files1();
            break;
        default:
            break;
        }
    }
}

void Client::Login()
{
    string tel, passwd, name;
    cout << "登录------------------------" << endl;
    cout << "请输入账号：" << endl;
    cin >> tel;
    cin.get();
    cout << "请输入密码：" << endl;
    cin >> passwd;
    json js;
    js["msgid"] = DL;
    js["id"] = tel;
    js["passwd"] = passwd;
    string request = js.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    char buffer[1024] = {0};
    len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
    if (-1 == len || 0 == len)
    {
        close(m_sockfd);
        exit(-1);
    }
    json js1 = json::parse(buffer);
    string state = js1["state"];
    if (state == "ok")
    {
        cout << "---------------------------" << endl;
        cout << "登录成功：" << js1["name"] << endl;
        suss_menu(js1);
    }
    else
    {
        cout << "账号或密码错误" << endl;
    }
}

void Client::Res()
{
    string tel, passwd, name;
    cout << "--注册-----------------------" << endl;
    cout << "请输入账号：" << endl;
    cin >> tel;
    cin.get();
    cout << "请输入密码：" << endl;
    cin >> passwd;
    cout << "请输入姓名·：" << endl;
    cin >> name;
    json js;
    js["msgid"] = ZC;
    js["id"] = tel;
    js["passwd"] = passwd;
    js["name"] = name;
    string request = js.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    char buffer[1024] = {0};
    len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
    if (-1 == len || 0 == len)
    {
        close(m_sockfd);
        exit(-1);
    }
    json js1 = json::parse(buffer);
    string state = js1["state"];
    if (state == "ok")
    {
        cout << "---------------------------" << endl;
        cout << "注册成功：" << endl;
        suss_menu(js1);
    }
    else
    {
        cout << "账号已存在" << endl;
    }
}

void Client::Show_File()
{
    json js1;
    js1["msgid"] = CK;
    string request = js1.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    char buffer[1024] = {0};
    len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
    if (-1 == len || 0 == len)
    {
        close(m_sockfd);
        exit(-1);
    }
    // cout<<buffer<<endl;
    json js2 = json::parse(buffer);
    string s = js2["state"];
    if (s == "error")
    {
        cout << "查看失败" << endl;
        return;
    }
    int n = js2["nfile"].get<int>();
    int m = js2["mfile"].get<int>();
    json js3 = js2["mdir"];
    json js4 = js2["ndir"];
    if (!js3.is_array() || !js4.is_array())
    {
        std::cerr << "解析结果不是数组！" << std::endl;
    }
    cout << "------目录文件------" << endl;
    if (m == 0)
    {
        cout << "----没有目录文件-----" << endl;
        cout << "-----------------------" << endl;
    }
    else
    {
        for (int i = 0; i < m; i++)
        {
            json j1 = js3[i];
            cout << j1["filename"] << endl;
        }
    }
    cout << "----目录文件结束-----" << endl;
    cout << "------普通文件------" << endl;
    if (n == 0)
    {
        cout << "----没有普通文件-----" << endl;
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            json j1 = js4[i];
            cout << j1["filename"] << endl;
        }
    }
    cout << "----普通文件结束-----" << endl;
}

void Client::Dowload_file()
{
    json js1;
    js1["msgid"] = XZ;
    cout << "请输入需要下载的文件名：" << endl;
    string filename;
    cin >> filename;
    if (filename.empty())
    {
        cout << "没有输入要下载的文件名" << endl;
        return;
    }
    js1["filename"] = filename;
    js1["status"] = "start";
    string request = js1.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    char buffer[1024] = {0};
    len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
    if (-1 == len || 0 == len)
    {
        close(m_sockfd);
        exit(-1);
    }
    json s1 = json::parse(buffer);
    if (s1["state"] == "error")
    {
        cout << "没有改文件或不是文件类型" << endl;
        return;
    }
    else
    {
        int size = s1["filesize"].get<int>();
        cout << "文件大小为：" << size << "\n是否下载 Y是 / N否" << endl;
        string op;
        cin >> op;
        if (op.compare("N") == 0 || op.compare("n") == 0)
        {
            cout << "结束下载" << endl;
            js1.clear();
            js1["msgid"] = XZ;
            js1["status"] = "stop";
            string request = js1.dump();
            int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
            if (len == -1)
            {
                cerr << "send login msg error:" << request << endl;
            }
            return;
        }
        string path = "/home/wangt/项目/File Transfer System/src/client/download/" + filename;
        int fd = open(path.c_str(), O_CREAT | O_WRONLY, 0777);
        if (fd == -1)
        {
            js1.clear();
            js1["msgid"] = XZ;
            js1["status"] = "stop";
            string request = js1.dump();
            int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
            if (len == -1)
            {
                cerr << "send login msg error:" << request << endl;
            }
            return;
        }
        cout << "开始下载" << endl;
        int currsize = 0;
        while (true)
        {
            js1.clear();
            js1["msgid"] = XZ;
            js1["status"] = "continue";
            string request = js1.dump();
            int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
            if (len == -1)
            {
                cerr << "send login msg error:" << request << endl;
            }
            char databuff[1024] = {0};
            int num = recv(m_sockfd, databuff, 1024, 0);
            if (num <= 0)
            {
                cout << "ser close Connect!" << endl;
                break;
            }
            json s3 = json::parse(databuff);
            string note = s3["note"].get<string>();
            write(fd, note.c_str(), note.size());
            currsize += num;
            if (currsize >= size)
            {
                cout << "下载完成" << endl;
                break;
            }
        }
        close(fd);
    }
}

void Client::Upload_file()
{
    string path = "/home/wangt/项目/File Transfer System/src/client/download/";
    DIR *pdir = opendir(path.c_str());
    if (pdir == nullptr)
    {
        cout << "目录文件错误" << endl;
        return;
    }
    struct dirent *dt;
    queue<string> v1, v2;
    while ((dt = readdir(pdir)) != nullptr)
    {
        if (strncmp(dt->d_name, ".", 1) == 0)
        {
            continue;
        }
        if (dt->d_type == DT_DIR)
        {
            // 目录文件
            v1.push(dt->d_name);
        }
        else
        {
            v2.push(dt->d_name);
        }
    }
    cout << "---------" << endl;
    cout << "目录文件" << endl;
    while (!v1.empty())
    {
        cout << v1.front() << endl;
        v1.pop();
    }
    cout << "目录文件结束" << endl;
    cout << "---------" << endl;
    cout << "---------" << endl;
    cout << "普通文件" << endl;
    while (!v2.empty())
    {
        cout << v2.front() << endl;
        v2.pop();
    }
    cout << "普通文件结束" << endl;
    cout << "---------" << endl;
    json js1;
    cout << "请输入需要上传的文件名：" << endl;
    string filename;
    cin >> filename;
    if (filename.empty())
    {
        cout << "没有输入要上传的文件名" << endl;
        return;
    }
    string pathname = path + filename;
    struct stat st;
    if (stat(pathname.c_str(), &st) == -1)
    {
        cout << "解析文件失败" << endl;
    }
    int size = st.st_size;
    cout << "文件大小：" << size << endl;
    cout << "是否要继续上传(y/n?)" << endl;
    string str;
    cin >> str;
    if (str != "y" && str != "Y")
    {
        cout << "结束上传" << endl;
        return;
    }
    int fd = open(pathname.c_str(), O_RDONLY);
    if (fd == -1)
    {
        cout << "上传失败" << endl;
        close(fd);
        return;
    }
    js1["msgid"] = SC;
    js1["filesize"] = size;
    js1["filename"] = filename;
    js1["note"];
    string request = js1.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    cout << "开始上传：" << endl;
    lseek(fd, 0, SEEK_CUR);
    int cursize = 0;
    while (true)
    {
        js1.clear();
        js1["msgid"] = RC;
        js1["filesize"] = size - cursize;
        js1["filename"] = filename;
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
            break;
        }
        cursize += num;
        js1["note"] = data;
        string request = js1.dump();
        int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
        if (len == -1)
        {
            cerr << "send login msg error:" << request << endl;
        }
    }
}

void Client::rm_files1()
{
    json js1;
    js1["msgid"] = DELETE;
    cout << "请输入需要删除的文件名：" << endl;
    string filename;
    cin >> filename;
    if (filename.empty())
    {
        cout << "没有输入要删除的文件名" << endl;
        return;
    }
    js1["filename"] = filename;
    js1["status"] = "start";
    string request = js1.dump();
    int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
    if (len == -1)
    {
        cerr << "send login msg error:" << request << endl;
    }
    char buffer[1024] = {0};
    len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
    if (-1 == len || 0 == len)
    {
        close(m_sockfd);
        exit(-1);
    }
    json s1 = json::parse(buffer);
    if (s1["state"] == "error")
    {
        cout << "没有改文件或不是文件类型" << endl;
        return;
    }
    else
    {
        int size = s1["filesize"].get<int>();
        cout << "文件大小为：" << size << "\n是否删除 Y是 / N否" << endl;
        string op;
        cin >> op;
        if (op.compare("N") == 0 || op.compare("n") == 0)
        {
            cout << "结束删除" << endl;
            js1.clear();
            js1["msgid"] = DELETE;
            js1["status"] = "stop";
            js1["filename"] = filename;
            string request = js1.dump();
            int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
            if (len == -1)
            {
                cerr << "send login msg error:" << request << endl;
            }
            return;
        }
        js1.clear();
        js1["msgid"] = DELETE;
        js1["status"] = "continue";
        js1["filename"] = filename;
        string request = js1.dump();
        int len = send(m_sockfd, request.c_str(), strlen(request.c_str()) + 1, 0);
        if (len == -1)
        {
            cerr << "send login msg error:" << request << endl;
        }
        char buffer[1024] = {0};
        len = recv(m_sockfd, buffer, 1024, 0); // 阻塞了
        if (-1 == len || 0 == len)
        {
            close(m_sockfd);
            exit(-1);
        }
        json s1 = json::parse(buffer);
        if(s1["state"]=="ok"){
            cout<<"删除成功"<<endl;
        }else{
            cout<<"删除失败"<<endl;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cerr << "command invalid! example: ./ChatClient 127.0.0.1 6000" << endl;
        exit(-1);
    }
    Client cli(argv[1], atoi(argv[2]));
    exit(0);
}