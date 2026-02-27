#include <stdio.h> 		/* Стандартный ввод-вывод */
#include <stdlib.h> 	/* Общие функции стандартной библиотеки */
#include <string.h> 	/* Для работы со строками */
#include <iostream>
#include <sstream>
#include <thread>
#include <algorithm>
#include <fstream>
#include <vector>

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
typedef struct ThttpQuery{
	string typeQ;
	string name;
	string accept; 
} httpQuery;

class HTTP
{
public:
	HTTP(string IP, uint16_t Port = 8000, string Dir_files = "site\0")
	{
		dir_files = Dir_files;
		//uint16_t port = (uint16_t)atoi(argv[2]);
		servAdr = inet_addr(IP.c_str());
		port = htons(Port); // Порт (с учетом сетевого порядка байтов)
		printf("HTTP server using IP = %s ( %x ) and Port = %i ( %x ) \n", IP.c_str(), servAdr, Port, port);
			
		listen_sock = socket(AF_INET, SOCK_STREAM, 0);
		if (listen_sock < 0) 
		{
						perror("Failed to create socket");
						return ;
		}
	
		struct sockaddr_in serverAddr;
		memset(&serverAddr, 0, sizeof(serverAddr));
		serverAddr.sin_family = AF_INET; // IPv4
		serverAddr.sin_port = port;
		//serverAddr.sin_addr = (in_addr) servAdr;

		// Преобразование IP-адреса из текстового в бинарный формат
		if (inet_pton(AF_INET, IP.c_str(), &(serverAddr.sin_addr)) <= 0) {
			perror("Invalid address/Address not supported");
			exit(EXIT_FAILURE);
		}	
	
		printf("listen_sock = %i \n IP = %x \n ", listen_sock, (unsigned int) servAdr );
	
		if ( bind(listen_sock, (const struct sockaddr *) &serverAddr, sizeof(serverAddr)) == -1 ) { printf("bind error \n"); return;}	
	
		if (listen(listen_sock, 10) == -1) { printf("listen error \n"); return;}
	}
	
	int ListenPortHTTP();

private:
	in_addr_t servAdr;
	uint16_t port;
	int listen_sock;
	string dir_files;
	
	string Parsing(const char* pre, const char*  post, char* buf);
	httpQuery httpQueryParsing(string buf);
	string HeadResponce(httpQuery Q, int sizeFile);
	vector<char> ReadFile(string nameFile);
};
