// MT25037 - Part A3 Client (Zero-Copy, Client Receives)
// ChatGPT is used for code generation, debugging, optimization and explanation.
// Client receives data and measures performance

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/socket.h>

#define NUM_FIELDS 8
#define ALIGNMENT 4096

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <server_ip> <port> <duration_sec> <msg_size>\n", argv[0]);
        exit(1);
    }

    const char *server_ip = argv[1];
    int port = atoi(argv[2]);
    int duration = atoi(argv[3]);
    size_t msg_size = atoi(argv[4]);
    
    // Calculate exact field_size without rounding
    size_t field_size = msg_size / NUM_FIELDS;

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

    // Allocate page-aligned buffers for receiving
    struct iovec iov[NUM_FIELDS];
    char *fields[NUM_FIELDS];

    for (int i = 0; i < NUM_FIELDS; i++) {
        fields[i] = aligned_alloc(ALIGNMENT, field_size);
        iov[i].iov_base = fields[i];
        iov[i].iov_len = field_size;
    }

    struct msghdr msg = {0};
    msg.msg_iov = iov;
    msg.msg_iovlen = NUM_FIELDS;

    struct timeval start, now, end;
    long messages = 0;
    size_t total_bytes = 0;

    gettimeofday(&start, NULL);

    // Client receives data using recvmsg()
    while (1) {
        ssize_t received = recvmsg(sock, &msg, 0);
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

    for (int i = 0; i < NUM_FIELDS; i++)
        free(fields[i]);

    close(sock);
    return 0;
}
