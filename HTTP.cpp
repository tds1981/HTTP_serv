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
	
	return res;
}

string HTTP::HeadResponce(httpQuery Q, int sizeFile)
{
	string res = "HTTP/1.1 200 OK\r\nVersion: HTTP/1.1\r\n";
	res += "Content-Type: " + Q.accept + "; charset=utf-8\r\n";
	res += "Content-Length: " + to_string(sizeFile) + "\r\n\r\n";
	return res;
}

int HTTP::ListenPortHTTP()
{
	while(1)
	{
		int client_sock = accept(listen_sock, NULL, NULL);
		if (client_sock < 0) { printf("accept error \n"); return -1;}
		else printf("\n --- client sock = %i --- \n", client_sock);
		
		//char buf[1024];
		string Q_buf = "\0";
		Q_buf.resize(2048);
		int n = recv(client_sock, (void*)Q_buf.c_str(), Q_buf.length(), 0);
		Q_buf.resize(n);
		//string namePars = Parsing("GET\0", "HTTP\0", buf);
		httpQuery Query = httpQueryParsing(Q_buf);
	
		string nameFile; 
		if(Query.name !="/") nameFile = "./" + dir_files + Query.name;
		else nameFile = "./" + dir_files + "/index.html";
		printf("%s ---- %s \n", nameFile.c_str(), Query.accept.c_str());
		printf("--------- Recv %i : ---------- \n %s \n", n, Q_buf.c_str());
	
		// Данные успешно получены
		// формируем тело ответа (HTML)
		vector<char> dataFile = ReadFile(nameFile);
		if (dataFile.size() && Query.typeQ == "GET") 
		{
		  string Head = HeadResponce(Query, dataFile.size());
		  vector<char> response; // тело ответа, сюда будет записываться ответ клиенту
		  response.resize(Head.length() + dataFile.size());
		  unsigned int ind = 0;
		  for(; ind<Head.length(); ind++) response[ind] = Head[ind];
		  copy(dataFile.begin(), dataFile.end(), response.begin()+ind);
	
		  int result = send(client_sock, (char*)response.data(), response.size(), 0); // Отправляем ответ клиенту с помощью функции send
		  printf("--- SEND %i --- \n%s\n", result, (char*)response.data());

		}
					
		close(client_sock);
		
	//threadMutex.lock();
        //if (ExitFlag) break;
        //threadMutex.unlock();

	}
	return 1;
}
