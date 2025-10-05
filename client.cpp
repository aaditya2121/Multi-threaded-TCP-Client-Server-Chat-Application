#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
constexpr int PORT = 8080;
constexpr char SERVER_IP[] = "127.0.0.1";
int main()
{
    int clientSocket;
    struct sockaddr_in serverAddr;
    char message[1024] = {0}; // Create socket
    if ((clientSocket = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Socket creation failed");
        return -1;
    }
    // Prepare server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr) <= 0)
    {
        perror("Invalid address/ Address not supported");
        return -1;
    }
    // Connect to server
    if (connect(clientSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Connection failed");
        return -1;
    }
    std::cout << "Connected to server" << std::endl;
    // Client communication loop
    while (true)
    {
        std::cout << "Enter message: ";
        std::cin.getline(message, 1024);
        send(clientSocket, message, strlen(message), 0);
        std::cout << "Message sent" << std::endl;
        // Clear buffer
        memset(message, 0, 1024);
        // Receive response from server
        int valread = read(clientSocket, message, 1024);
        std::cout << "Server response: " << message << std::endl;
    }
    close(clientSocket);
    return 0;
}