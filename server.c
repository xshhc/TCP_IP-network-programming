#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

void error_messag(char *message){

    fprintf(stderr, message);
    putc('\n', stderr);
    exit(1);
}

int main(){

    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;

    server_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(server_sock == -1){
        error_messag("server socket failed!");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(1234);

    if(bind(server_sock, (struct sockaddr_in *)&server_addr, sizeof(server_addr)) == -1){
        error_messag("server bind failed!");
    }

    if(listen(server_sock, 5) == -1){
        error_messag("server listen failed!");
    }

    socklen_t client_addr_len = sizeof(client_addr);
    client_sock = accept(server_sock, (struct sockaddr_in *)&client_addr, &client_addr_len);

    if(client_sock == -1){
        error_messag("server accept failed!");
    }

    char buffer[1024] = {0};
    read(client_sock, buffer, sizeof(buffer));
    puts(buffer);

    write(client_sock, buffer, sizeof(buffer));

    close(client_sock);
    close(server_sock);

    return 0;
}