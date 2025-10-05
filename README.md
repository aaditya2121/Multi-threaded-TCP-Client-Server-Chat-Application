Multi-Threaded TCP Chat Application
This is a basic client-server chat application implemented in C++ using sockets and multi-threading for concurrent client handling. The server can accept multiple simultaneous client connections, and each client's communication is managed in a separate thread.

Features
TCP Communication: Uses Transmission Control Protocol (TCP) for reliable, ordered, and error-checked delivery of data.

Multi-Threading: The server uses the <thread> library to create a new thread for each connected client, allowing it to handle multiple clients concurrently without blocking the main loop.

Echo Functionality: The server receives a message from a client and immediately echos the exact same message back to that client.

Simple Command Line Interface: Both the client and server run on the command line for input and output.

Requirements
To compile and run this project, you need:

A C++ compiler that supports C++11 or later (for <thread> support), such as g++.

A Unix-like operating system (Linux, macOS, etc.) which provides the necessary POSIX socket APIs (sys/socket.h, netinet/in.h, unistd.h, etc.).

How to Compile and Run
1. Save the Code
Save the server code in a file named server.cpp and the client code in a file named client.cpp.

2. Compile
Use the following commands to compile the server and client files. Note the -pthread flag which is essential for linking the multi-threading library.

Bash

# Compile the Server
g++ server.cpp -o server -pthread

# Compile the Client
g++ client.cpp -o client -pthread
3. Run the Server
Start the server first. It will wait for incoming connections on port 8080.

Bash

./server
Output Example:

Server listening on port 8080
4. Run the Client(s)
Open one or more new terminal windows and run the client program in each.

Bash

./client
Output Example:

Connected to server
Enter message:
5. Communicate
Type a message in the client terminal and press Enter. The server will print the received message and then send the message back to the client, which will print the "Server response".

Client Interaction Example:

Enter message: Hello, Server!
Message sent
Server response: Hello, Server!
Enter message:
Server Terminal Output Example (when a client connects and sends a message):

New client connected
Message from client: Hello, Server!
Code Details
File	Description	Key Functions/Concepts
server.cpp	The main server application.	socket(), bind(), listen(), accept(), std::thread, handleClient()
client.cpp	The client application.	socket(), inet_pton(), connect(), send(), read()

Export to Sheets
Server Implementation Notes
Port: Defined as 8080 (constexpr int PORT = 8080).

handleClient: This function is executed by a separate thread for each client. It loops to receive, print, and echo back messages until the client disconnects.

clientThread.detach(): This is used to allow the thread's resources to be automatically released upon its exit, ensuring the server doesn't have to explicitly join the thread, which is necessary for a server that handles an indefinite number of connections.

Client Implementation Notes
Server IP: Defined as 127.0.0.1 (constexpr char SERVER_IP[] = "127.0.0.1"), which is the localhost address, meaning the client and server are expected to run on the same machine.

Communication Loop: Continuously prompts the user for input (std::cin.getline), sends the message, and then waits to read the server's response.
