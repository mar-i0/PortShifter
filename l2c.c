#include "relay.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    int listenfd, clientfd, remotefd;
    uint16_t listen_port, remote_port;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <listen_port> <remote_host> <remote_port>\n",
                argv[0]);
        return 1;
    }

    listen_port = (uint16_t)atoi(argv[1]);
    remote_port = (uint16_t)atoi(argv[3]);

    ignore_sigpipe();

    listenfd = tcp_listen("0.0.0.0", listen_port);
    fprintf(stderr, "[*] listening on 0.0.0.0:%u\n", listen_port);

    /* reap children */
    signal(SIGCHLD, SIG_IGN);

    for (;;) {
        clientfd = tcp_accept(listenfd);

        if (fork() == 0) {
            close(listenfd);
            remotefd = tcp_connect(argv[2], remote_port);
            relay(clientfd, remotefd);
            _exit(0);
        }

        close(clientfd);
    }

    return 0;
}
