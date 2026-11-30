#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 3) { fprintf(stderr, "usage: %s IPv6 port\n", argv[0]);
        return 2; }
    char *end = NULL;
    long port = strtol(argv[2], &end, 10);
    if (*end || port < 1 || port > 65535) return 2;
    int fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) { perror("socket"); return 1; }
    struct sockaddr_in6 peer = {0};
    peer.sin6_family = AF_INET6;
    peer.sin6_port = htons((unsigned short)port);
    if (inet_pton(AF_INET6, argv[1], &peer.sin6_addr) != 1) {
        fprintf(stderr, "invalid IPv6 address\n"); close(fd); return 2;
    }
    const char payload[] = "meter=MTR-A,seq=1042,energy_wh=15820";
    ssize_t n = sendto(fd, payload, strlen(payload), 0,
                       (struct sockaddr *)&peer, sizeof(peer));
    if (n < 0) { perror("sendto"); close(fd); return 1; }
    printf("queued %zd payload bytes\n", n);
    close(fd); return 0;
}
