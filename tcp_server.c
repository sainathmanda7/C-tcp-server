#include <stdio.h> //For Print statements 
#include <stdlib.h> //For memory,Program control etc
#include <string.h> // For String operations
#include <unistd.h> //For Linux or Unix systems
#include <arpa/inet.h> //For Internet operations
#include <sys/socket.h> //for socket or endpoint n/w functions
#include <netinet/in.h> //IPv4 adressing 

#define PORT 8081
#define BUFFER_SIZE 1024

signed main() {
    int server_fd; //server file descriptor
    server_fd=socket(AF_INET,SOCK_STREAM,0); //(IPv4,TCP,defualt)
    /* If Socket Returns:
    Socket() generally returns the lowest available FD
        0   -   stdin
        1   -   stdout
        2   -   stderror
        For Unusual error it returns -1
    */ 
    if(server_fd<0){
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    printf("Successfully created socket \n");

    struct sockaddr_in address;

    address.sin_family = AF_INET; //IPv4    
    address.sin_addr.s_addr=INADDR_ANY; //uint_32 bit to store IPv4
    address.sin_port=htons(PORT); //PORT = 8080


    //BINDING PORT 8080 to Server_fd
    int bind_val = bind(server_fd,(struct sockaddr *)&address, sizeof(address));

    if(bind_val<0){
        perror("Bind failed\n");
        exit(EXIT_FAILURE);
    }
    printf("Successfully bound to %d\n",PORT);

    //Listening through Server
    int listen_val=listen(server_fd,3);
    if(listen_val<0){
        perror("Listen Failed");
        exit(EXIT_FAILURE);
    }
    printf("Server is listening on port %d\n",PORT);

    while(1){
        //Accepting the Call
        int addrlen=sizeof(address);
        int new_socket;
        new_socket = accept(server_fd,(struct sockaddr *)&address,(socklen_t *)&addrlen);
        if(new_socket<0){
            perror("Accept Failed");
            continue;
        }
        printf("Connection accepted\n");


        //Receiving Input
        char buffer[BUFFER_SIZE]={0};
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        if(valread>0){
            buffer[valread]='\0';
            printf("Client says: %s\n",buffer);
        }

        //Sending Reply
        char server_message[]="HTTP/1.1 200 OK\r\n\r\nHi from TCP Server";
        send(new_socket,server_message,strlen(server_message),0);
        printf("Message sent to Server\n");

        //Close the connection
        close(new_socket);
    }
    close(server_fd);
    return 0;

}