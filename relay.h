#ifndef RELAY_H
#define RELAY_H

#include <stdint.h>

void relay(int fd1, int fd2);
int  tcp_listen(const char *host, uint16_t port);
int  tcp_accept(int listenfd);
int  tcp_connect(const char *host, uint16_t port);
void ignore_sigpipe(void);

#endif
