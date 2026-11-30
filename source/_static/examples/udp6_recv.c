#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    char *end = NULL; long port = strtol(argv[1], &end, 10);
    if (*end || port < 1 || port > 65535) return 2;
    int fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) { perror("socket"); return 1; }
    struct sockaddr_in6 local = {0};
    local.sin6_family = AF_INET6;
    local.sin6_port = htons((unsigned short)port);
    local.sin6_addr = in6addr_any;
    if (bind(fd, (struct sockaddr *)&local, sizeof(local)) < 0) {
        perror("bind"); close(fd); return 1;
    }
    char buffer[512];
    for (;;) {
        ssize_t n = recvfrom(fd, buffer, sizeof(buffer)-1, 0, NULL, NULL);
        if (n < 0) { perror("recvfrom"); break; }
        buffer[n] = '\0'; printf("RX %zd bytes: %s\n", n, buffer);
    }
    close(fd); return 0;
}
