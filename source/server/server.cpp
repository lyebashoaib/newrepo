#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

using namespace std;

#define PORT 8080
void *handleClient(void *arg) 
{
    int client_fd = *((int *)arg);
    char buffer[1024];
    
    int bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_read <= 0) 
    {
        cout << "Error reading from client\n";
        close(client_fd);
        return nullptr;
    }

    buffer[bytes_read] = '\0';  

    if (strstr(buffer, "login") != nullptr) 
    {

        send(client_fd, "{\"status\":\"success\",\"message\":\"User logged in\"}", 46, 0);
    } 
    else if (strstr(buffer, "create_file") != nullptr) 
    {

        send(client_fd, "{\"status\":\"success\",\"message\":\"File created\"}", 47, 0);
    } 
    else 
    {
        send(client_fd, "{\"status\":\"error\",\"message\":\"Unknown command\"}", 53, 0);
    }

    close(client_fd);
    return nullptr;
}

int main() 
{
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) 
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) 
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(server_fd, 3) < 0) 
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    cout << "Server running on port " << PORT << ". Waiting for clients...\n";

    while (true)
    {

        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) 
        {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        pthread_t thread_id;
        pthread_create(&thread_id, nullptr, handleClient, (void *)&new_socket);
        pthread_detach(thread_id);
    }

    close(server_fd);
    return 0;
}
