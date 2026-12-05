#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/stat.h>

#define PORT 8080
#define MAX_BUFFER 2048

int server_fd;

// Bonus: Signal handler for graceful termination (Ctrl+C)
void handle_sigint(int sig) {
    printf("\n[Server] Caught signal %d. Shutting down gracefully...\n", sig);
    if (server_fd >= 0) {
        close(server_fd);
    }
    exit(0);
}

int main() {
    int new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER];

    // Register signal handler for SIGINT
    signal(SIGINT, handle_sigint);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port 8080
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        memset(buffer, 0, MAX_BUFFER);
        int valread = read(new_socket, buffer, MAX_BUFFER - 1);
        if (valread <= 0) {
            close(new_socket);
            continue;
        }

        // Null-terminate filename
        buffer[valread] = '\0';
        // Strip trailing newline if any
        buffer[strcspn(buffer, "\r\n")] = 0;

        printf("[Server] Requested file: '%s'\n", buffer);

        // Check file existence and size
        struct stat st;
        char response[MAX_BUFFER];
        memset(response, 0, MAX_BUFFER);

        if (stat(buffer, &st) != 0) {
            snprintf(response, MAX_BUFFER, "ERROR: File not found or invalid file name.");
        } else if (st.st_size > 2048) {
            snprintf(response, MAX_BUFFER, "ERROR: File size exceeds the allowed limit of 2048 characters.");
        } else {
            FILE *f = fopen(buffer, "r");
            if (!f) {
                snprintf(response, MAX_BUFFER, "ERROR: Could not open file.");
            } else {
                size_t bytes_read = fread(response, 1, MAX_BUFFER - 1, f);
                response[bytes_read] = '\0';
                fclose(f);
            }
        }

        // Send response back to client
        write(new_socket, response, strlen(response));
        close(new_socket);
    }

    return 0;
}