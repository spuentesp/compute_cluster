#include <iostream>
#include <sys/socket.h> //socket API
#include <netinet/in.h> //ip address structure
#include <arpa/inet.h>  //inet_pton
#include <unistd.h>     //close
#include <cstring>      //memset

int main(){
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0){
        perror("[WORKER] Socket creation failed");
        return -1;  
    }   
    std::cout << "[WORKER] starting worker" << std::endl;
    sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080); //htons converts host byte order to network byte order

    // Convert IPv4 and IPv6 addresses from text to binary form
    if(inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0){
        perror("[WORKER] Invalid address/ Address not supported");
        return -1;
    }

    //Handshake
    std::cout << "[WORKER] Attempting connection to master at 127.0.0.1:8080..." << std::endl;
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("[WORKER] Connection Failed"); // Esto te diría "Connection refused" si el Master está apagado
        return -1;
    }
    std::cout << "[WORKER] ¡Conectado exitosamente!" << std::endl;

    const char* message = "HI MASTER, THIS IS WORKER";
    send(sock, message, strlen(message), 0);
    std::cout << "[WORKER] Message sent to master" << std::endl;

    char buffer[1024] = {0};
    std::cout << "[WORKER] waiting for master..." << std::endl;
    
    ssize_t valread = read(sock, buffer, 1024);
    if (valread > 0) {
        std::cout << "[WORKER] Master response: " << buffer << std::endl;
    }

    std::cout << "[WORKER] Task completed. Closing." << std::endl;
    close(sock);
    return 0;

    close(sock);
    return 0;
}

