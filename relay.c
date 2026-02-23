#include "relay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define BUF_SIZE 4096

void ignore_sigpipe(void)
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &sa, NULL);
}

void relay(int fd1, int fd2)
{
    char buf1[BUF_SIZE], buf2[BUF_SIZE];
    fd_set rfds;
    int maxfd = (fd1 > fd2 ? fd1 : fd2) + 1;
    ssize_t n;

    (void)buf2; /* both buffers used below */

    for (;;) {
        FD_ZERO(&rfds);
        FD_SET(fd1, &rfds);
        FD_SET(fd2, &rfds);

        if (select(maxfd, &rfds, NULL, NULL, NULL) < 0) {
            if (errno == EINTR)
                continue;
            perror("select");
            break;
        }

        if (FD_ISSET(fd1, &rfds)) {
            n = read(fd1, buf1, BUF_SIZE);
            if (n <= 0)
                break;
            if (write(fd2, buf1, (size_t)n) <= 0)
                break;
        }

        if (FD_ISSET(fd2, &rfds)) {
            n = read(fd2, buf2, BUF_SIZE);
            if (n <= 0)
                break;
            if (write(fd1, buf2, (size_t)n) <= 0)
                break;
        }
    }

    close(fd1);
    close(fd2);
}

int tcp_listen(const char *host, uint16_t port)
{
    int fd;
    int opt = 1;
    struct sockaddr_in addr;

    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        exit(1);
    }

    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
    inet_pton(AF_INET, host, &addr.sin_addr);

    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(fd);
        exit(1);
    }

    if (listen(fd, 5) < 0) {
        perror("listen");
        close(fd);
        exit(1);
    }

    return fd;
}

int tcp_accept(int listenfd)
{
    int fd;
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);

    fd = accept(listenfd, (struct sockaddr *)&addr, &len);
    if (fd < 0) {
        perror("accept");
        exit(1);
    }

    fprintf(stderr, "[+] connection from %s:%d\n",
            inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));

    return fd;
}

int tcp_connect(const char *host, uint16_t port)
{
    int fd;
    struct addrinfo hints, *res, *rp;
    char portstr[6];

    snprintf(portstr, sizeof(portstr), "%u", port);

    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(host, portstr, &hints, &res) != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", host);
        exit(1);
    }

    for (rp = res; rp; rp = rp->ai_next) {
        fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (fd < 0)
            continue;
        if (connect(fd, rp->ai_addr, rp->ai_addrlen) == 0)
            break;
        close(fd);
    }

    if (!rp) {
        fprintf(stderr, "connect to %s:%u failed\n", host, port);
        freeaddrinfo(res);
        exit(1);
    }

    fprintf(stderr, "[+] connected to %s:%u\n", host, port);
    freeaddrinfo(res);
    return fd;
}
