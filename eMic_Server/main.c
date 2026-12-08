
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdbool.h>
#include <stdint.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT                        8080
#define AUDIO_BUFFER_SIZE           4096 / 2
#define RECORD_SECOND               5
#define SAMPLE_RATE                 11025
#define SAMPLE_SIZE                 4
#define SAMPLE_ONE_SECOND           SAMPLE_RATE * SAMPLE_SIZE
#define RECORD_FILE_SIZE_LIMIT      SAMPLE_ONE_SECOND* RECORD_SECOND

BOOL Record_PCM(SOCKET s);

int main(void)
{
    WSADATA wsa;
    SOCKET server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);

    // 1. Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        printf("WSAStartup failed\n");
        return 1;
    }

    // 2. Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (server_fd == INVALID_SOCKET)
    {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    // 3. Configure server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // 4. Bind
    if (bind(server_fd,
             (struct sockaddr *)&server_addr,
             sizeof(server_addr)) == SOCKET_ERROR)
    {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    // 5. Listen
    if (listen(server_fd, 5) == SOCKET_ERROR)
    {
        printf("Listen failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);

    // 6. Accept client
    client_fd = accept(server_fd,
                       (struct sockaddr *)&client_addr,
                       &client_len);

    if (client_fd == INVALID_SOCKET)
    {
        printf("Accept failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Client connected: %s\n",
           inet_ntoa(client_addr.sin_addr));

    char ok[20];
    recv(client_fd, ok, sizeof(ok), 0);
    if(strcmp(ok, "ok") != 0)
    {
        printf("mic init failed %s\n", ok);
        goto err_record;
    }

    // 7. Receive and send
    while (1)
    {
        char cmd[20];
        printf("1.Record audio\r\n");

        scanf("%s", cmd);
        int ret = send(client_fd, cmd, strlen(cmd), 0);
        if(ret <= 0)
        {
            printf("send failed\n");
            goto err_record;
        }

        if(!Record_PCM(client_fd))
        {
            goto err_record;
        }

        system("ffmpeg -y -f s32le -ar 11025 -ac 1 -i audio.pcm -c:a aac -b:a 128k audio.aac");
    }

err_record:
    // 8. Cleanup
    closesocket(client_fd);
    closesocket(server_fd);
    WSACleanup();

    return 0;
}


BOOL Record_PCM(SOCKET s)
{
    FILE *fp = fopen("audio.pcm", "wb");
    if(!fp)
    {
        printf("file open failed\n");
        return false;
    }

    char* buffer[AUDIO_BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));

    UINT32 fileSize = 0;

    int second = RECORD_SECOND;
    int offset = 0;
    
    while (1)
    {
        int ret = recv(s, buffer, AUDIO_BUFFER_SIZE, 0);
        if(ret <= 0)
        {
            printf("recv failed %d %d\n", ret, s);
            goto err_recv;
        }

        fwrite(buffer, ret, 1, fp);
        fileSize += ret;

        if(fileSize >= offset)
        {
            printf("%d seconds remaining...\n", second--);
            offset += SAMPLE_ONE_SECOND;
        }

        if(fileSize >= RECORD_FILE_SIZE_LIMIT)
        {
            send(s, "-1", 2, 0);
            fclose(fp);
            return true;
        }

    }
    
err_recv:
    fclose(fp);

    return false;
}