#include "relay.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/select.h>

int main(int argc, char *argv[])
{
    int lfd1, lfd2, cfd1 = -1, cfd2 = -1;
    uint16_t port1, port2;
    fd_set rfds;
    int maxfd;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <listen_port1> <listen_port2>\n", argv[0]);
        return 1;
    }

    port1 = (uint16_t)atoi(argv[1]);
    port2 = (uint16_t)atoi(argv[2]);

    ignore_sigpipe();

    lfd1 = tcp_listen("0.0.0.0", port1);
    fprintf(stderr, "[*] listening on 0.0.0.0:%u\n", port1);

    lfd2 = tcp_listen("0.0.0.0", port2);
    fprintf(stderr, "[*] listening on 0.0.0.0:%u\n", port2);

    /* Accept whichever arrives first via select(), then block on the other */
    while (cfd1 < 0 || cfd2 < 0) {
        FD_ZERO(&rfds);
        if (cfd1 < 0) FD_SET(lfd1, &rfds);
        if (cfd2 < 0) FD_SET(lfd2, &rfds);
        maxfd = (lfd1 > lfd2 ? lfd1 : lfd2) + 1;

        if (select(maxfd, &rfds, NULL, NULL, NULL) < 0) {
            perror("select");
            return 1;
        }

        if (cfd1 < 0 && FD_ISSET(lfd1, &rfds))
            cfd1 = tcp_accept(lfd1);
        if (cfd2 < 0 && FD_ISSET(lfd2, &rfds))
            cfd2 = tcp_accept(lfd2);
    }

    close(lfd1);
    close(lfd2);

    fprintf(stderr, "[*] relaying traffic\n");
    relay(cfd1, cfd2);

    return 0;
}
