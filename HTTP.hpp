#include <iomanip>
#include <stdio.h> 		/* Стандартный ввод-вывод */
#include <stdlib.h> 	/* Общие функции стандартной библиотеки */
#include <string.h> 	/* Для работы со строками */
#include <iostream>
#include <sstream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <fcntl.h>
#include <chrono>
#include <thread>
#include <mutex>
#include <pqxx/pqxx>

#ifdef _WIN32
#include <winsock2.h> 	/* Windows Socket API */
#include <ws2tcpip.h> 	/* Windows дополнительные функции для IP */
#pragma comment(lib, "ws2_32.lib") /* Подключение библиотеки WinSock */
#else
#include <unistd.h> 		/* UNIX стандартные системные вызовы */
#include <arpa/inet.h>	 	/* Для функций преобразования адресов */
#include <sys/socket.h> 	/* Базовые сокеты */
#include <netinet/in.h> 	/* Internet-адреса */
#include <errno.h> 			/* Коды ошибок */

#endif

using namespace std;

#pragma pack(push,1)
struct httpQuery{
	string typeQ;
	string name;
	string accept; 
    string nameFile;
};


class HTTP
{
public:
	HTTP(string Ip, uint16_t Port = 8000, string Dir_files = "site\0")
	{
        dir_files = Dir_files; 
        if (inet_pton(AF_INET, Ip.c_str(), &IP) <= 0) { perror("Invalid address/Address not supported"); exit(EXIT_FAILURE); }	
        port = htons(Port); // Порт (с учетом сетевого порядка байтов)
        //IP = inet_addr(Ip.c_str());
        printf("HTTP server using IP = %s and Port = %i  \n", inet_ntoa(IP), Port);

		//in_addr_t servAdr = inet_addr(IP.c_str());		 
	}

	int ListenPortHTTP();
    void closeListenPort() { workServer=false; while(work>0) printf("Work thread : %i \n", work); };
    static mutex mut;
    int work = 0;
   
protected:
    int createListenSocket();
    string Parsing(const char* pre, const char*  post, char* buf);
	httpQuery httpQueryParsing(string buf);
    vector<char>  GetResponce(httpQuery Query);
    static int Log(struct sockaddr_in Client_addr, int Sock, string request, string NameFile, int send);
    virtual vector<char> ReadSocket(int sock) { vector<char> buf(2048);  int n = recv(sock, (void *)buf.data(), buf.size(), 0); buf.resize(n);  return buf; }
    virtual int WriteSocket(int sock, vector<char> buf){ int n = send(sock, buf.data(), buf.size(), 0);  return n; }
    static vector<char> ReadFile(string nameFile);

	uint16_t port;
    struct in_addr IP;
	string dir_files;
    bool workServer=false;
private:
	string HeadResponce(httpQuery Q, int sizeFile);
    static int ProcessingRequest(HTTP* obj, int cl_sock,  struct sockaddr_in Client_addr);
    
};
