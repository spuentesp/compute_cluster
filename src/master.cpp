#include <iostream>
#include <sys/socket.h> //socket API
#include <netinet/in.h> //ip address structure
#include <unistd.h>     //close
#include <cstring>      //memset

int main(){
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == 0){
        perror("[MASTER] Socket creation failed");
        return -1;  
    }   

    int opt = 1;
    // Forcefully attaching socket to the port 8080
    // SO_REUSEADDR option allows the socket to be bound to an address that is already in use.
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080); //htons converts host byte order to network byte order

    // socket binding to phisical port
    if(bind(server_fd, (struct sockaddr *)&address, sizeof(address))<0){
        perror("Bind failed");
        return -1;
    }

    listen(server_fd, 3);
    std::cout << "[MASTER] Server is listening on port 8080" << std::endl;

    int client_socket = accept(server_fd, nullptr, nullptr);
    if(client_socket < 0){
        perror("[MASTER] Accept failed");
        return -1;
    }
    
    std::cout << "[MASTER] Connection accepted from worker" << std::endl;

    char buffer[1024] = {0};
    ssize_t valread = read(client_socket, buffer, 1024);
    if(valread < 0){
        perror("[MASTER] Read failed");
        return -1;
    }else{
        std::cout << "[MASTER] Received from worker: " << buffer << std::endl;
    }

    const char* response = "[MASTER] Hello Worker, message received loud and clear!";
    send(client_socket, response, strlen(response), 0);
    std::cout << "[MASTER] Worker response sent." << std::endl;

    close(client_socket);
    close(server_fd);
    return 0;
}




