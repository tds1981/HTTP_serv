#include "HTTP.hpp"

string HTTP::Parsing(const char* pre, const char*  post, char* buf)
{
	std::string s;
	int i_pre=0;  int pre_fin=0;
	int i_post=0; int post_fin =0;
	for(unsigned int i=0; buf[i]!=0; i++)
	{
		if (pre[i_pre]) 
			if(buf[i] == pre[i_pre]) i_pre++; else i_pre=0;
		else {pre_fin =i; break;}
	
	}
	
	for(unsigned int i=pre_fin; buf[i]!=0; i++)
	{	
		if (post[i_post])
			if (buf[i] == post[i_post]) i_post++; else i_post=0;
		else {post_fin = i; ; break;}
	}
	
	for(unsigned int i=pre_fin+1; i<post_fin-i_post-1; i++) s+=buf[i];
	return s;
} 

vector<char> HTTP::ReadFile(string nameFile)
{	
	vector<char> F;
	fstream f(nameFile);
	if (!f.is_open()) { printf("file %s not found \n", nameFile.c_str()); return F;}
	else
	   while(!f.eof()) { F.push_back(f.get());}
	return F;
}
	
//string Head ="HTTP/1.1 200 OK\r\nVersion: HTTP/1.1\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: " ;	

httpQuery HTTP::httpQueryParsing(string buf)
{
	httpQuery res;
	int offset = buf.find("GET");
	if (offset != -1) 
	{
	  res.typeQ = "GET";
	  offset+=4;
	  res.name = buf.substr(offset, buf.find(" HTTP")-offset);
	  
	  offset = buf.find("Accept: ")+8;
	  res.accept = buf.substr(offset, buf.find(",", offset)-offset);
	  
	}
	else offset = buf.find("POST");
	
    if(res.name !="/") res.nameFile = "./" + dir_files + res.name;
    else res.nameFile = "./" + dir_files + "/index.html";

	return res;
}

string HTTP::HeadResponce(httpQuery Q, int sizeFile)
{
	string res = "HTTP/1.1 200 OK\r\nVersion: HTTP/1.1\r\n";
	res += "Content-Type: " + Q.accept + "; charset=utf-8\r\n";
	res += "Content-Length: " + to_string(sizeFile) + "\r\n\r\n";
	return res;
}
vector<char> HTTP::GetResponce(httpQuery Query)
{
    vector<char> dataFile = ReadFile(Query.nameFile);
    vector<char> response(0); // тело ответа, сюда будет записываться ответ клиенту
    if (dataFile.size() && Query.typeQ == "GET") 
    {
		string Head = HeadResponce(Query, dataFile.size());
		response.resize(Head.length() + dataFile.size());
		unsigned int ind = 0;
		for(; ind<Head.length(); ind++) response[ind] = Head[ind];
		copy(dataFile.begin(), dataFile.end(), response.begin()+ind);
    }
    return response; 
}

int HTTP::Log(struct sockaddr_in Client_addr, int Sock, string request, string NameFile, int send)
{
try {

    string clientIP = inet_ntoa(Client_addr.sin_addr);
    int clientPort = ntohs(Client_addr.sin_port);
    // Строка подключения с параметрами
       pqxx::connection conn("dbname=html_serv user=postgres password=1981 hostaddr=127.0.0.1 port=5432"); 

    // Проверяем, успешно ли установлено подключение
    if (conn.is_open()) 
    {
        pqxx::work txn(conn); // Начинаем транзакцию
         // Вставка записи в таблицу
      
        string sql = "INSERT INTO Log (ip, port, sock, namefile,  received, sended, request) VALUES ('" + clientIP + "', "+ to_string(clientPort)+", " +   
                     to_string(Sock) + ", '"+ NameFile + "', " + to_string(request.length())+ ", "+ to_string(send) + ", '"+ request + "' );";
        //printf("%s \n", sql.c_str());
        txn.exec(sql);   
        txn.commit(); // Фиксируем транзакцию (сохраняем изменения)
        return 1;
    } else 
    { // Не удалось подключиться к базе данных.
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::ofstream out;                       // поток для записи
        out.open("LogFile.txt", std::ios::app); // окрываем файл для записи 
        out << put_time(localtime(&now_c), "%F %T") <<" ip="<< clientIP.c_str() <<" (resv=" << request.length() << ") "<< NameFile.c_str()<<" "<< " (send=" <<send<<")"<<std::endl; 
        return 2;
    }

  } catch (const std::exception &e) {
    std::cerr << "Ошибка: " << e.what() << std::endl;
    return -1;
  }

  return 0;
}

int HTTP::ProcessingRequest(HTTP* obj, int cl_sock,  struct sockaddr_in Client_addr)
{          // mut.lock(); obj->works++; mut.unlock();

            vector<char> client_buf = obj->ReadSocket(cl_sock);
            string client_str(client_buf.data(), client_buf.size());
		    //string namePars = Parsing("GET\0", "HTTP\0", buf);
		    httpQuery Query = obj->httpQueryParsing(client_str);
            vector<char> response = obj->GetResponce(Query);
            int send_n = 0;
            if(response.size()) send_n = obj->WriteSocket(cl_sock, response);
            Log(Client_addr, cl_sock, client_str, Query.nameFile, send_n); 
               
            close(cl_sock); 
            // mut.lock(); obj->works--; mut.unlock();
            return 1;
}
    
#pragma pack(push,1)
int HTTP::createListenSocket()
{
    int listen_sock = socket(AF_INET, SOCK_STREAM , 0);    
	if (listen_sock < 0) { perror("Failed to create socket");  return -1; }	
    else printf("Listen socket : %i  \n", listen_sock);

    struct sockaddr_in serverAddr;
	memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET; // IPv4
	serverAddr.sin_port = port;
    serverAddr.sin_addr.s_addr = IP.s_addr; //inet_addr("192.168.0.141");
    // Преобразование IP-адреса из текстового в бинарный формат

	if ( bind(listen_sock, (const struct sockaddr *) &serverAddr, sizeof(serverAddr)) == -1 ) { printf("bind error \n"); return -2;}
    else printf("bind OK  \n"); 	
	
	if (listen(listen_sock, 10) == -1) { printf("listen error \n"); return -3;}
    else printf("server listen port ...  \n"); 
 
    return  listen_sock;
}

int HTTP::ListenPortHTTP()
{
    work++; workServer=true;
    int listen_sock = createListenSocket();  
    if (listen_sock<0) workServer=false; 

    struct sockaddr_in cli_addr;
    socklen_t addr_len = sizeof(cli_addr);
    int client_sock;
    fcntl(listen_sock, F_SETFL, O_NONBLOCK);
	while(work>0 && workServer)
	{
		client_sock = accept(listen_sock, (struct sockaddr *)&cli_addr, &addr_len); //(struct sockaddr *)&cli_addr
        
		if (client_sock > 0 )   // { printf("accept error \n"); }
        {
            std::thread ProcessingRequestThread(&ProcessingRequest, this, client_sock, cli_addr);	
            ProcessingRequestThread.detach();
            //ProcessingRequest(client_sock, cli_addr.sin_addr, dir_files);
		}			
	}
    close(listen_sock);  
    printf("Server stopped \n");
    work--;
	return 1;
}
