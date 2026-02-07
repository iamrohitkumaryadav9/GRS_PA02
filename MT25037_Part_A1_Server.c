// MT25037 - Part A1 Server (Two-Copy, Server Sends)
// ChatGPT is used for code generation, debugging, optimization and explanation.
// Server sends data to client using send()

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/time.h>

typedef struct {
    int client_fd;
    size_t msg_size;
    struct sockaddr_in client_addr;
} client_ctx_t;

void *client_handler(void *arg) {
    client_ctx_t *ctx = (client_ctx_t *)arg;
    int fd = ctx->client_fd;
    size_t msg_size = ctx->msg_size;

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ctx->client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("[+] Connected to %s:%d\n", client_ip, ntohs(ctx->client_addr.sin_port));

    struct timeval tv = {2, 0};
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    // Allocate buffer and send data to client
    char *buffer = malloc(msg_size);
    if (buffer) {
        memset(buffer, 'A', msg_size);
        // Server sends data repeatedly
        while (send(fd, buffer, msg_size, 0) > 0);
        free(buffer);
    }

    printf("[-] Client %s:%d disconnected.\n", client_ip, ntohs(ctx->client_addr.sin_port));
    close(fd);
    free(ctx);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <port> <msg_size> <threads>\n", argv[0]);
        exit(1);
    }

    int port = atoi(argv[1]);
    size_t msg_size = atoi(argv[2]);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }
    
    listen(server_fd, 10);
    printf("A1 Server listening on port %d with msg_size %zu...\n", port, msg_size);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        
        if (client_fd < 0) continue;

        client_ctx_t *ctx = malloc(sizeof(*ctx));
        ctx->client_fd = client_fd;
        ctx->msg_size = msg_size;
        ctx->client_addr = client_addr;

        pthread_t tid;
        if (pthread_create(&tid, NULL, client_handler, ctx) == 0) {
            pthread_detach(tid);
        } else {
            close(client_fd);
            free(ctx);
        }
    }
    return 0;
}
