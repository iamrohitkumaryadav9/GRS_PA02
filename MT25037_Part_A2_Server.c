// MT25037 - Part A2 Server (One-Copy, Server Sends)
// ChatGPT is used for code generation, debugging, optimization and explanation.
// Server sends data using sendmsg() with 8 dynamically allocated fields

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define NUM_FIELDS 8

typedef struct {
    int client_fd;
    struct sockaddr_in client_addr;
    size_t field_size;
} client_ctx_t;

void *client_handler(void *arg) {
    client_ctx_t *ctx = (client_ctx_t *)arg;
    int fd = ctx->client_fd;
    size_t field_size = ctx->field_size;

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &ctx->client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
    printf("[+] (A2) Connected to %s:%d\n", client_ip, ntohs(ctx->client_addr.sin_port));

    struct timeval tv = {2, 0};
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    // Create 8 dynamically allocated string fields
    struct iovec iov[NUM_FIELDS];
    char *fields[NUM_FIELDS];
    for (int i = 0; i < NUM_FIELDS; i++) {
        fields[i] = malloc(field_size);
        memset(fields[i], 'A' + i, field_size);
        iov[i].iov_base = fields[i];
        iov[i].iov_len = field_size;
    }

    struct msghdr msg = {0};
    msg.msg_iov = iov;
    msg.msg_iovlen = NUM_FIELDS;

    // Server sends data using sendmsg()
    while (sendmsg(fd, &msg, 0) > 0);

    for (int i = 0; i < NUM_FIELDS; i++) free(fields[i]);
    printf("[-] (A2) Disconnected from %s\n", client_ip);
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
    size_t field_size = msg_size / NUM_FIELDS;
    
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {.sin_family = AF_INET, .sin_addr.s_addr = INADDR_ANY, .sin_port = htons(port)};
    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, 10);
    printf("A2 Server (One-Copy) listening on port %d with msg_size %zu (field_size %zu)...\n", port, msg_size, field_size);

    while (1) {
        struct sockaddr_in caddr;
        socklen_t clen = sizeof(caddr);
        int cfd = accept(server_fd, (struct sockaddr *)&caddr, &clen);
        if (cfd < 0) continue;

        client_ctx_t *ctx = malloc(sizeof(*ctx));
        ctx->client_fd = cfd;
        ctx->client_addr = caddr;
        ctx->field_size = field_size;

        pthread_t tid;
        if (pthread_create(&tid, NULL, client_handler, ctx) == 0) pthread_detach(tid);
        else { close(cfd); free(ctx); }
    }
    return 0;
}
