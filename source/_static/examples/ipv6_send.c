#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <IPv6> <port>\n", argv[0]);
        return 1;
    }
    char *end = NULL;
    long port = strtol(argv[2], &end, 10);
    if (!end || *end || port < 1 || port > 65535) return 2;
    int fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) { perror("socket"); return 3; }
    struct sockaddr_in6 dst = {0};
    dst.sin6_family = AF_INET6;
    dst.sin6_port = htons((unsigned short)port);
    if (inet_pton(AF_INET6, argv[1], &dst.sin6_addr) != 1) {
        fprintf(stderr, "Invalid IPv6 address\n");
        close(fd); return 4;
    }
    const char *msg = "meter=01,voltage=230.5,current=1.25";
    ssize_t n = sendto(fd, msg, strlen(msg), 0,
                       (struct sockaddr *)&dst, sizeof(dst));
    if (n < 0) perror("sendto");
    else printf("sent %zd bytes\n", n);
    close(fd);
    return n < 0 ? 5 : 0;
}
