#include "HTTPS.hpp"

int HTTPS::SSL_init()
{
    if(!bio_err)
    {
        SSL_library_init();
        OpenSSL_add_all_algorithms();
        SSL_load_error_strings();
        bio_err=BIO_new_fp(stderr,BIO_NOCLOSE);
    }
       
    //signal(SIGPIPE,sigpipe_handle);  /* Назначаем обработчик сигнала SIGPIPE который нам может послать ОС при попытки записи в закрытое соединение*/

   // const SSL_METHOD* method = TLS_client_method();
    ctx = SSL_CTX_new(SSLv23_method());
    if (!ctx) { std::cerr << "Failed to create SSL context: " << ERR_error_string(ERR_get_error(), nullptr) << std::endl; return -1;  }

    vector<char> key_file = ReadFile("./" + dir_files + "/server.key");
    vector<char> pem_file = ReadFile("./" + dir_files + "/server.pem");
/* Load our keys and certificates*/
    if(!(SSL_CTX_use_certificate_file(ctx, (const char *)pem_file.data(), SSL_FILETYPE_PEM)))
    {
        printf("Не удалось загрузить файл сертификата\n");
    }

    if(!(SSL_CTX_use_PrivateKey_file(ctx, (const char *)key_file.data(), SSL_FILETYPE_PEM)))
    {
        printf("Не удалось загрузить файл ключей\n");
    }

    return 1;
}

SSL* HTTPS::SSL_Socket(int client_socket)
{
    SSL *ssl = SSL_new(ctx);
    if (SSL_set_fd(ssl, client_socket) != 1) { ERR_print_errors_fp(stderr); return nullptr;}

    int accept_res = SSL_accept(ssl);
	if (accept_res <= 0) {
        // Произошла ошибка во время рукопожатия
        int err = SSL_get_error(ssl, accept_res);
        fprintf(stderr, "SSL_accept ошибка: %d\n", err);
        ERR_print_errors_fp(stderr);
    } else printf("TLS-соединение успешно установлено!\n");
 
    return ssl;
}

int HTTPS::Processing_SSL_Request(HTTPS* obj, int client_socket, struct sockaddr_in Client_addr)
{
        SSL *ssl = obj->SSL_Socket(client_socket);
    
        vector<char> client_buf = obj->ReadSocket(ssl);
        string client_str(client_buf.data(), client_buf.size());
        httpQuery Query = obj->httpQueryParsing(client_str);
        vector<char> response = obj->GetResponce(Query);
        int send_n = 0;
        if(response.size()) send_n = obj->WriteSocket(ssl, response);
        Log(Client_addr, client_socket, client_str, Query.nameFile, send_n); 

        SSL_shutdown(ssl);
        SSL_free(ssl);
        close(client_socket);
        return 1;
}

int HTTPS::ListenPortHTTPS()
{
    work++; workServer=true;
    SSL_init();
    
    int listen_sock = createListenSocket();  
    if (listen_sock<0) workServer=false; 

    struct sockaddr_in cli_addr;
    socklen_t addr_len = sizeof(cli_addr);
    int client_socket;
    //fcntl(listen_sock, F_SETFL, O_NONBLOCK);
	while(work>0 && workServer)
	{
		client_socket = accept(listen_sock, (struct sockaddr *)&cli_addr, &addr_len); //(struct sockaddr *)&cli_addr
        
        if (client_socket > 0 )  
        {   
           // Processing_SSL_Request(this, client_socket, cli_addr); 
             std::thread ProcessingSSL(&Processing_SSL_Request, this, client_socket, cli_addr);	
             ProcessingSSL.detach();	
        }
    }
    close(listen_sock);  
    printf("Server stopped \n");
    work--;

    return 1;
}



//-------------------------------------------------------------------------------------------------------------------
 /*   SSL_library_init();
    OpenSSL_add_all_algorithms();
    SSL_load_error_strings();

    const SSL_METHOD* method = TLS_client_method();
    SSL_CTX* ctx = SSL_CTX_new(method);
    if (!ctx) {
        std::cerr << "Failed to create SSL context: " << ERR_error_string(ERR_get_error(), nullptr) << std::endl;
        return -1;
    }

    int listen_sock = createListenSocket();
    if (listen_sock>0) work = true; else return -2;

    SSL *ssl = SSL_new(ctx);
    if (SSL_set_fd(ssl, listen_sock) != 1) { ERR_print_errors_fp(stderr); return -3;}

    struct sockaddr_in cli_addr;
    socklen_t addr_len = sizeof(cli_addr);
    int client_sock;
	while(work)
	{
		int ssl_err = SSL_accept(ssl);
        if (ssl_err <= 0) { ERR_print_errors_fp(stderr); SSL_shutdown(ssl); SSL_free(ssl); close(listen_sock); return -1; }
        else
        {
           // std::thread ProcessingRequestThread(&ProcessingRequest, client_sock, cli_addr.sin_addr, dir_files);	
           // ProcessingRequestThread.detach();
            //ProcessingRequest(client_sock, cli_addr.sin_addr, dir_files);
		}			
	}
 
    SSL_CTX_free(ctx);
    close(listen_sock); 
    printf("Server stopped \n");*/
