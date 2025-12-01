//Не стал сильно заморачиваться над клиентом, вдруг это зря)
#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void test_tcp_client(const std::string& ip, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        return;
    }

    sockaddr_in serv_addr{};
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &serv_addr.sin_addr);

    if (connect(sockfd, (sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("Connection failed");
        close(sockfd);
        return;
    }

    std::cout << "Connected to server!" << std::endl;

    std::string message;
    char buffer[1024];

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, message);

        if (message == "quit") break;

        std::string send_msg = message + "\n";
        send(sockfd, send_msg.c_str(), send_msg.length(), 0);

        ssize_t bytes_read = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            std::cout << "Server: " << buffer;
        } else {
            std::cout << "Server disconnected" << std::endl;
            break;
        }
    }

    close(sockfd);
}

int main() {
    test_tcp_client("127.0.0.1", 8080);
    return 0;
}