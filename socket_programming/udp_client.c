#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
int main(){
int client_socket ;
struct sockaddr_in server_addr;
char buffer[1024]="Hello";
client_socket = socket(AF_INET,SOCKDGRAM,0); 
if(client_socket==-1){
    perror("socket creation failed");
    exit(EXIT_FAILURE);
}

printf("Client created socket");
server_addr.sin_family = AF_INET;
server_addr.sin_port = htons(8080);
server_addr.sin_addr.s_addr=INADDR_ANY;

sendto(client_socket,buffer,strlen(buffer),0,(struct sockaddr *)&server_addr,sizeof(server_addr));
recvfrom(client_socket,buffer,sizeof(buffer),0,NULL,NULL);
printf("Server: %s",buffer);
close(client_socket);
return 0;


}















