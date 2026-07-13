// #include<stdio.h> 
// #include<stdlib.h>
// #include<string.h>
// #include<unistd.h>
// #include<sys/socket.h>
// #include<arpa.inet.h>

// int main(){
//     //socket descriptor 
//     int client_socket;

//     //server address
//     struct sockaddr_in server_addr; 

//     //message buffer
//     char buffer[1024] = "Hello Server"; 

//     //create tcp socket 
//     client_socket = socket(AF_INET,SOCK_STREAM,0);

//     if(client_socket==-1){
//         perror("Socket creation failed");
//         exit(EXIT_FAILURE);

//     }

//     printf("Client socket created successfully.\n"); 

//     // configure to server 
//     server_addr.sin_family = AF_INET; 
//     server_addr.sin_port = htons(8080);
//     server_addr.sin_addr.s_addr = INADDR_ANY; 

//     //connect to server 
//     if(connect(client_socket,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
//         perror("Connection failed");
//         close(client_socket);
//         exit(EXIT_FAILURE);
//     }

//     printf("Connected to server successfullly");

//     //send message to server 
//     send(client_socket,buffer,strlen(buffer),0); 
//     // receiver reply from server 
//     recv(client_socket, buffer, sizeof(buffer),0);

//     printf("Server: %s\n",buffer);

//     //close socket 
//     close(client_socket);

//     return 0;













// }


#include<stdio.h> 
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
int main(){
    int client_socket; 
    struct sockaddr_in server_addr;
    char buffer[1204]="Hello";
    client_socket = socket(AF_INET,SOCK_STREAM,0);
    if(client_socket==-1){
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Client created socket"); 
    server_addr.sin_family = AF_INET; 
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr=INADDR_ANY;
    if(connect(client_socket,(struct sockaddr *)&server_addr,sizeof(server_addr))<0){
        perror("Connection failed");
        close(client_socket);
        exit(EXIT_FAILURE);
    }
    send(client_socket,buffer,strlen(buffer),0);
    recv(client_socket,buffer,sizeof(buffer),0);
    printf("Server: %s",buffer);
    close(client_socket);
    return 0;
}















