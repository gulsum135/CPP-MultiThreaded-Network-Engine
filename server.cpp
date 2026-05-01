#include <iostream>
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <unistd.h>     
#include <thread>       
#include <mutex>        
#include <string.h>

std::mutex mtx;         
int connection_count = 0;

void client_handler(int client_socket) {
    char buffer[1024] = {0};
    std::string sunucu_cevabi;

    while(true) {
        memset(buffer, 0, 1024);
        int valread = read(client_socket, buffer, 1024);
        
        if (valread <= 0 || strcmp(buffer, "exit") == 0) {
            std::cout << "Istemci ayrildi." << std::endl;
            break;
        }

        std::cout << "\n[Istemci]: " << buffer << std::endl;

        // SUNUCU CEVAP YAZIYOR
        std::cout << "[Siz - Sunucu]: ";
        std::getline(std::cin, sunucu_cevabi); 
        
        send(client_socket, sunucu_cevabi.c_str(), sunucu_cevabi.length(), 0);
    }
    close(client_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;         
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(8080);       

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 5);

    std::cout << "Sohbet Sunucusu Baslatildi. Baglanti bekleniyor..." << std::endl;

    while(true) {
        new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        std::thread t(client_handler, new_socket);
        t.detach(); 
    }

    return 0;
}