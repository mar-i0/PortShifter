#include "relay.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int fd1, fd2;
    uint16_t port1, port2;

    if (argc != 5) {
        fprintf(stderr, "Usage: %s <host1> <port1> <host2> <port2>\n", argv[0]);
        return 1;
    }

    port1 = (uint16_t)atoi(argv[2]);
    port2 = (uint16_t)atoi(argv[4]);

    ignore_sigpipe();

    fprintf(stderr, "[*] connecting to %s:%u\n", argv[1], port1);
    fd1 = tcp_connect(argv[1], port1);

    fprintf(stderr, "[*] connecting to %s:%u\n", argv[3], port2);
    fd2 = tcp_connect(argv[3], port2);

    fprintf(stderr, "[*] relaying traffic\n");
    relay(fd1, fd2);

    return 0;
}
