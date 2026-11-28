#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdint.h>
#include <errno.h>

// fatal errors
static void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Send all bytes of a buffer until all are sent
static void send_all(int sock, const char *buf, size_t len) {
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = send(sock, buf + sent, len - sent, 0);
        if (n <= 0) die("send");
        sent += n;
    }
}

// Read line from socket and returns number of characters read or -1 
static int read_line(int sock, char *buf, size_t maxlen) {
    size_t i = 0;
    char c;
    while (i < maxlen - 1) {
        ssize_t n = recv(sock, &c, 1, 0);
        if (n <= 0) return -1; 
        if (c == '\n') break; 
        buf[i++] = c;
    }
    buf[i] = '\0';
    return (int)i;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s NETID@umass.edu port host\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    char *netid = argv[1];
    int port = atoi(argv[2]);
    char *host = argv[3];

    // Create TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) die("socket");

    // Set up server address needed
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0)
        die("inet_pton");

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        die("connect");

    // Send identification string
    char hello[256];
    snprintf(hello, sizeof(hello), "cs230 HELLO %s\n", netid);
    send_all(sock, hello, strlen(hello));

    // Process incoming messages until final flag
    char line[1024];
    while (1) {
        if (read_line(sock, line, sizeof(line)) < 0) {
            fprintf(stderr, "Connection closed unexpectedly\n");
            break;
        }

        // Dandle STATUS messages
        if (strncmp(line, "cs230 STATUS ", 13) == 0) {
            char op[10];
            unsigned int num;
            if (sscanf(line, "cs230 STATUS %9s %u", op, &num) != 2) {
                fprintf(stderr, "Malformed STATUS line: %s\n", line);
                break;
            }

            unsigned int result = 0;
            uint32_t n = num;   // 32-bit unsigned

            if (strcmp(op, "LEFT") == 0) {
                unsigned int shift = num % 10; 
                result = (unsigned int)n << shift;
            }
            else if (strcmp(op, "RIGHT") == 0) {
                unsigned int shift = num % 10;
                result = (unsigned int)n >> shift; 
            }
            else if (strcmp(op, "OR") == 0) {
                uint32_t hex_digit = n & 0xF; 
                uint32_t mask = hex_digit * 0x11111111;
                result = n | mask;
            }
            else if (strcmp(op, "AND") == 0) {
                uint32_t hex_digit = n & 0xF;
                uint32_t mask = hex_digit * 0x11111111;
                result = n & mask;
            }
            else {
                fprintf(stderr, "Unknown operation: %s\n", op);
                break;
            }

            // Send the answer back to server
            char answer[256];
            snprintf(answer, sizeof(answer), "cs230 %u\n", result);
            send_all(sock, answer, strlen(answer));
        }

        // Handle final BYE message with flag
        else if (strstr(line, " BYE") != NULL) {
            char flag[128];
            if (sscanf(line, "cs230 %127s BYE", flag) == 1) {
                printf("Flag: %s\n", flag);
                break; 
            } else {
                fprintf(stderr, "Malformed BYE line: %s\n", line);
                break;
            }
        }

        // unexpected error handling
        else {
            fprintf(stderr, "Unexpected message: %s\n", line);
            break;
        }
    }

    close(sock);
    return 0;
}
