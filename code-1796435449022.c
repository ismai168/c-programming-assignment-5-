#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER 2048

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER];
    char filename[256];

    if (argc > 1) {
        strncpy(filename, argv[1], sizeof(filename) - 1);
    } else {
        printf("Enter filename to request: ");
        if (fgets(filename, sizeof(filename), stdin) == NULL) {
            return 1;
        }
        filename[strcspn(filename, "\r\n")] = 0; // Remove newline
    }

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return -1;
    }

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed. Is the server running?\n");
        return -1;
    }

    // Send filename request
    send(sock, filename, strlen(filename), 0);

    // Receive response
    memset(buffer, 0, MAX_BUFFER);
    int valread = read(sock, buffer, MAX_BUFFER - 1);
    if (valread > 0) {
        printf("\n--- Server Response ---\n%s\n-----------------------\n", buffer);
    } else {
        printf("No response from server.\n");
    }

    close(sock);
    return 0;
}