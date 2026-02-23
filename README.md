# PortShifter

TCP traffic relay toolkit written in C for pivoting and port-forwarding scenarios. Three lightweight binaries cover all common relay patterns.

## Binaries

| Binary | Pattern | Description |
|--------|---------|-------------|
| `l2c` | Listen → Connect | Listens on a local port; for each client, connects to a remote host and relays traffic bidirectionally. Forks per connection. |
| `c2c` | Connect → Connect | Connects to two remote endpoints and relays traffic between them. |
| `l2l` | Listen → Listen | Listens on two local ports, accepts one connection on each, and relays traffic between them. |

## Build

```bash
make        # builds l2c, c2c, l2l
make clean  # removes binaries
```

Requires `gcc` and a POSIX system (Linux, macOS, BSD).

## Usage

### l2c — Listen-to-Connect

```
./l2c <listen_port> <remote_host> <remote_port>
```

Forward local port 8888 to a remote service:

```bash
./l2c 8888 10.0.0.5 22
```

### c2c — Connect-to-Connect

```
./c2c <host1> <port1> <host2> <port2>
```

Bridge two remote endpoints:

```bash
./c2c 10.0.0.5 4444 192.168.1.10 22
```

### l2l — Listen-to-Listen

```
./l2l <listen_port1> <listen_port2>
```

Wait for a connection on each port, then relay between them:

```bash
./l2l 7777 8888
```

## Architecture

All three binaries share a common relay core (`relay.c` / `relay.h`):

- **`relay(fd1, fd2)`** — `select()`-based bidirectional copy loop (4 KB buffer per direction).
- **`tcp_listen()`** — bind + listen with `SO_REUSEADDR`.
- **`tcp_accept()`** — accept a single connection.
- **`tcp_connect()`** — resolve hostname and connect via `getaddrinfo`.
- **`ignore_sigpipe()`** — prevents `SIGPIPE` from killing the process on broken pipes.

## License

MIT
