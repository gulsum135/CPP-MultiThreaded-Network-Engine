#include <iostream>
#include <sys/socket.h> 
#include <arpa/inet.h>  
#include <unistd.h>     
#include <string.h>

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[1024] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) return -1;

    serv_addr.sin_family = AF_INET;   
    serv_addr.sin_port = htons(8080); 

    if(inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) return -1;

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cout << "Baglanti hatasi!" << std::endl;
        return -1;
    }

    std::cout << "Sohbete baglandiniz! Cikmak icin 'exit' yazin." << std::endl;

    std::string mesaj;
    while(true) {
        std::cout << "Siz: ";
        std::getline(std::cin, mesaj); // Kullanicidan satiri oku

        send(sock, mesaj.c_str(), mesaj.length(), 0);

        if (mesaj == "exit") break;

        memset(buffer, 0, 1024);
        read(sock, buffer, 1024);
        std::cout << buffer << std::endl;
    }

    close(sock);
    return 0;
}