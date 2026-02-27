#include "HTTP.hpp"

int main(int argc, char **argv)
{
	if (argc < 3) { printf("usage: a.out <IPaddress> <Port> <Directory_Site> \n"); return -1;}
	
	HTTP ServHTTP ( (const char *) argv[1], (uint16_t)atoi(argv[2]), (const char *) argv[3] );
	ServHTTP.ListenPortHTTP();
	
	return 1;
}
