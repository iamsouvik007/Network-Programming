#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(){
    int server_socket; 
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);
    char buffer[1024]={0};
    server_socket = socket(AF_INET,SOCK_DGRAM,0);
    if(server_socket==-1){
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Socket created successfully");
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(server_socket,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Binding successfull");

    recvfrom(server_socket,buffer,sizeof(buffer),0,(struct sockaddr *)&client_addr,&addr_size);
    printf("Client: %s",buffer);
    sendto(server_socket,"Hi",strlen("Hi"),0,(struct sockaddr *)&client_addr,addr_size);
    close(server_socket);

    return 0;
}










