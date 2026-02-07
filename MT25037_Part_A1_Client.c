// MT25037 - Part A1 Client (Two-Copy, Client Receives)
// ChatGPT is used for code generation, debugging, optimization and explanation.
// Client receives data from server and measures throughput/latency

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <server_ip> <port> <duration_sec> <msg_size>\n", argv[0]);
        exit(1);
    }

    const char *server_ip = argv[1];
    int port = atoi(argv[2]);
    int duration = atoi(argv[3]);
    size_t msg_size = atoi(argv[4]);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock);
        exit(1);
    }

    char *buffer = malloc(msg_size);
    if (!buffer) {
        perror("malloc");
        close(sock);
        exit(1);
    }

    struct timeval start, now;
    long messages = 0;
    size_t total_bytes = 0;

    gettimeofday(&start, NULL);

    // Client receives data for fixed duration
    while (1) {
        ssize_t received = recv(sock, buffer, msg_size, 0);
        if (received <= 0) break;

        messages++;
        total_bytes += received;

        gettimeofday(&now, NULL);
        double elapsed =
            (now.tv_sec - start.tv_sec) +
            (now.tv_usec - start.tv_usec) / 1e6;

        if (elapsed >= duration)
            break;
    }

    struct timeval end;
    gettimeofday(&end, NULL);

    double total_time =
        (end.tv_sec - start.tv_sec) +
        (end.tv_usec - start.tv_usec) / 1e6;

    double latency_us = (total_time / messages) * 1e6;

    printf("Messages: %ld\n", messages);
    printf("Total bytes: %zu\n", total_bytes);
    printf("Total time: %.6f sec\n", total_time);
    printf("Average latency: %.2f us\n", latency_us);

    double throughput_gbps =
        (total_bytes * 8.0) / (total_time * 1e9);

    printf("Throughput: %.6f Gbps\n", throughput_gbps);

    free(buffer);
    close(sock);
    return 0;
}
