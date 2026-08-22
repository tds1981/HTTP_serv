// ./a.out 192.168.0.141 8080 ../innovation-tds.ru

#include "HTTPS.hpp"
//#include <thread>

int main(int argc, char **argv)
{
	//if (argc < 3) { printf("Command: ./Myserv <IPaddress> <Port> <Directory_Site> \n"); return -1;}
	
	//HTTP ServHTTP ( (const char *) argv[1], (uint16_t)atoi(argv[2]), (const char *) argv[3] );
	//ServHTTP.ListenPortHTTP();
    
   // HTTP ServHTTP ("192.168.0.141", 8080, "innovation-tds.ru");
   // ServHTTP.ListenPortHTTP();

    //std::thread myThread(&HTTP::ListenPortHTTP, &ServHTTP);	
    //myThread.detach();

    HTTPS ServHTTPS ("192.168.0.141", 7443, "innovation-tds.ru");
   // ServHTTPS.ListenPortHTTPS();
    std::thread myThread2(&HTTPS::ListenPortHTTPS, &ServHTTPS);	
    myThread2.detach();
    
    printf("For out, press q \n");
    sleep(10000);
    while(ServHTTPS.work > 0) 
    { 
        char c = cin.get(); 
        if( c == 27 || c == 'q' || c == 'Q' ) { ServHTTPS.closeListenPort(); } 
    }

	return 1;
}
