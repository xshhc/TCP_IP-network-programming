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

    int server_sock;
    struct sockaddr_in client_addr;

    server_sock = socket(PF_INET, SOCK_STREAM, 0);
    if(server_sock == -1){
        error_messag("server socket failed!");
    }

    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    client_addr.sin_port = htons(1234);

    if(connect(server_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) == -1){
        error_messag("client connect failed!");
    }

    if(server_sock == -1){
        error_messag("client accept failed!");
    }

    char buffer[1024] = "Hello, I'm client!\n";

    puts("write message to server ...");
    write(server_sock, buffer, sizeof(buffer));

    puts("read message from server ...");
    read(server_sock, buffer, sizeof(buffer));
    puts(buffer);

    close(server_sock);

    return 0;
}