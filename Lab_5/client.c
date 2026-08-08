#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int sock = 0;
    struct sockaddr_in serv_addr;

    char buffer[BUFFER_SIZE];
    char input[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);

     if (sock < 0)
    {
        perror("Socket creation failed\n");
        return 1;
    }

    // 2. Define server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0)
    {
        perror("Invalid address!\n");
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("socket creation failed!\n");
        return 1;
    }

    printf("Connected to server.\n");
    printf("Enter request in the format:\n");
    printf("ANALYZE | TEXT\n");
    printf("Type bye to exit.\n\n");

    while (1)
    {
        // user input
        printf("Enter text: ");
        fgets(input, BUFFER_SIZE, stdin);

        input[strcspn(input, "\n")] = '\0';

        send(sock, input, strlen(input), 0);

        if (strcmp(input, "bye") == 0)
        {
            printf("Conection closed.\n");
            break;
        }

        memset(buffer, 0, BUFFER_SIZE);


        int n = read(sock, buffer, sizeof(buffer) - 1);

        if (n <= 0)
        {
            printf("Server disconnected.\n");
            break;
        }

        buffer[n] = '\0';

        printf("Server response: %s\n", buffer);
    }

    close(sock);

    return 0;
}
