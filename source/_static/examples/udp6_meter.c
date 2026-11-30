#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <IPv6-address>\n", argv[0]);
        return 1;
    }
    int fd = socket(AF_INET6, SOCK_DGRAM, 0);
    if (fd < 0) { perror("socket"); return 1; }
    struct sockaddr_in6 dst = {0};
    dst.sin6_family = AF_INET6;
    dst.sin6_port = htons(5683); /* lab example UDP port */
    if (inet_pton(AF_INET6, argv[1], &dst.sin6_addr) != 1) {
        fprintf(stderr, "invalid IPv6 address\n");
        close(fd); return 1;
    }
    const char msg[] = "meter_power_w=125";
    ssize_t sent = sendto(fd, msg, strlen(msg), 0,
                          (struct sockaddr *)&dst, sizeof(dst));
    if (sent < 0) { perror("sendto"); close(fd); return 1; }
    printf("sent %zd application bytes\n", sent);
    close(fd);
    return 0;
}
