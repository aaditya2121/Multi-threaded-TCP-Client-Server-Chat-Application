#include <iostream>
#include <thread>
#include <vector>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
constexpr int PORT = 8080;
constexpr int MAX_CLIENTS = 5;
void handleClient(int clientSocket)
{
    char buffer[1024] = {0};
    int valread;
    while ((valread = read(clientSocket, buffer, 1024)) > 0)
    {
        std::cout << "Message from client: " << buffer << std::endl;
        send(clientSocket, buffer, strlen(buffer), 0);
        memset(buffer, 0, 1024);
    }
    close(clientSocket);
    std::cout << "Client disconnected" << std::endl;
}
int main()
{
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addrLen = sizeof(clientAddr);
    // Create socket
    if ((serverSocket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("Socket creation failed");
        return -1;
    }
    // Prepare server address structure
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);
    // Bind socket to address
    if (bind(serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror ("Bind failed");
        return -1;
    }
    // Listen for incoming connections
    if (listen(serverSocket, MAX_CLIENTS) < 0)
    {
        perror("Listen failed");
        return -1;
    }
    std::cout << "Server listening on port " << PORT << std::endl;
    // Accept incoming connections and handle each in a new thread
    while (true)
    {
        if ((clientSocket = accept(serverSocket, (struct sockaddr *)&clientAddr, &addrLen)) < 0)
        {
            perror("Accept failed");
            continue;
        }
        std::cout << "New client connected" << std::endl;
        // Handle client communication in a separate thread
        std::thread clientThread(handleClient, clientSocket);
        clientThread.detach(); // Detach thread to allow it to run independently
    }
    close(serverSocket);
    return 0;
}