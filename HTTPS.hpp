#include "HTTP.hpp"
#include <openssl/ssl.h>
#include <openssl/err.h>

using namespace std;

static void sigpipe_handle(int x){};

class HTTPS : public HTTP
{
public:
    HTTPS(string Ip, uint16_t Port = 443, string Dir_files = "site\0") : HTTP(Ip, Port, Dir_files)
	{
        printf("SSL connect ...  \n");
    }

    int ListenPortHTTPS();
    BIO *bio_err=0;
private:
    SSL_CTX* ctx;
    int SSL_init();
    SSL* SSL_Socket(int clientSock);
    static int Processing_SSL_Request(HTTPS* obj, int client_socket, struct sockaddr_in Client_addr);
    vector<char> ReadSocket  (SSL *ssl) { vector<char> buf(2048);  int n = SSL_read(ssl, buf.data(), buf.size()- 1); return buf; }
    int WriteSocket (SSL *ssl, vector<char> buf) {  int n = SSL_write(ssl, buf.data(), buf.size() - 1);  return n; }
};
