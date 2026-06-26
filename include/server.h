// used int everywhere instead of u32, because first of all, numbers can be negative and secondly backend api works in c language expecting 'int' data type


#pragma once
#include <iostream>
#include <string>
#include <sys/socket.h> // api for linux socket
#include <netinet/in.h> // used for finding internet address
#include <unistd.h>     // for close() and read()

class TCPServer {
private:
    int server_fd; // server file descriptor, integer id for listening door given by OS
    int client_fd; // When client connects, OS creates private pipeline, and it is id of that pipeline
    struct sockaddr_in address; // a structure which basically contais features to store IP address and port number.

public:
    TCPServer(int port) {  // constructor, same name because it is immediately called, and it starts working without waiting for some return command

        server_fd = socket(AF_INET,SOCK_STREAM,0); // asking OS to give a socket and AF_inet indicates to use standard IPv4 and sock stream means use "tcp" (transmission control protocol)

        if (server_fd < 0) { // error code -1
            std::cerr << "Can't create socket\n"; // cerr is unbuffered, immediately gets output
            exit(EXIT_FAILURE);
        }

        
        address.sin_family = AF_INET; // use socket internet family of standard ipv4 address
        address.sin_addr.s_addr = INADDR_ANY; // the address stored should be from anywhere, any available network interface
        address.sin_port = htons(port); // host to network short (different processors read bytes forward or backward (endianness), so it converts port number to universal internet format)



        if (bind(server_fd,(struct sockaddr*)&address,sizeof(address)) < 0) { // try to bind socket server_fd to port stored by address , and size of address given to OS to bind
            std::cerr << "Bind failed as port is not free\n"; // if returned -1, then port not free
            exit(EXIT_FAILURE);
        }

        
        if (listen(server_fd, 3) < 0) { // listen means start taking incoming requests and 3 tells how much size of queue allowed at a time
            std::cerr << "Couldn't listen\n";
            exit(EXIT_FAILURE);
        }
        std::cout << "Exchange Server listening on Port " << port << "...\n";
    }

    
    void accept_connection() { // it freezes the program until someone actually connects
        int addrlen = sizeof(address);
        client_fd = accept(server_fd,(struct sockaddr*)&address,(socklen_t*)&addrlen);
        if (client_fd < 0) {
            std::cerr << "No client accepted\n";
            exit(EXIT_FAILURE);
        }
        std::cout << "\nClient Connected!\n";
    }

    std::string read_message() {
        char info[1024] = {0}; // can store max 1024 bytes of information from client
        int valread = read(client_fd,info,1024); // max 1024 bytes should be read
        if (valread > 0) {
            return std::string(info);
        }
        return ""; // client disconnected or error
    }


    void send_message(const std::string& msg) { // can send a desired message to client after some processing
        send(client_fd, msg.c_str(), msg.length(), 0); //c_str() converts modern cpp string to raw C, which OS could understand
    }

    ~TCPServer() { // ~ is destructor and is used to close the constructor
        close(client_fd); // if we dont close them, computer will run out of file descriptor
        close(server_fd);
    }
};