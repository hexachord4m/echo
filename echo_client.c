#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <getopt.h>

#define DEFAULT_PORT "8080"
#define USAGE "Usage: %s [--host <host>] [--port <port>]\n"

static int open_connection(char *host, char *port);

static struct option longopts[] = {
    {"host", required_argument, NULL, 'h'},
    {"port", required_argument, NULL, 'p'},
    {"help", no_argument, NULL, '?'},
    {0, 0, 0, 0}
};

int main(int argc, char *argv[]) {
    char *host = "localhost";
    char *port = DEFAULT_PORT;
    int opt;
    char buf[1024];

    while ((opt = getopt_long(argc, argv, "", longopts, NULL)) != -1) {
        switch (opt) {
            case 'h':
                host = optarg;
                break;
            case 'p':
                port = optarg;
                break;
            case '?':
                fprintf(stdout, USAGE, argv[0]);
                exit(0);
            default:
                break;
        }
    }

    int sock = open_connection(host, port);

    while (1) {
        printf("<< ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            exit(0);
        }

        if (send(sock, buf, strlen(buf), 0) <= 0) {
            perror("send failed.");
            exit(1);   
        }

        ssize_t bytes_received = recv(sock, buf, sizeof(buf), 0);
        if (bytes_received < 0) {
            perror("recv failed.");
            exit(1);
        } else if (bytes_received == 0) {
            fprintf(stderr, "empty response.\n");
            exit(1);
        }

        fprintf(stdout, ">> %s", buf);
    }

    close(sock);
    exit(0);
}

static int open_connection(char *host, char *port) {
    struct addrinfo hints, *res, *ai;
    int err;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_INET;          // IPv4
    hints.ai_socktype = SOCK_STREAM;    // TCP
    
    if ((err = getaddrinfo(host, port, &hints, &res)) != 0) {
        fprintf(stderr, "%s\n", gai_strerror(err));
        exit(1);
    }

    for (ai = res; ai; ai = ai->ai_next) {
        int sock = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (sock < 0) {
            fprintf(stdout, "sock=%d\n", sock);
            continue;
        }

        if (connect(sock, ai->ai_addr, ai->ai_addrlen) < 0) {
            fprintf(stdout, "connect failed.\n");
            close(sock);
            continue;
        }

        fprintf(stdout, "connect to %s:%s\n", host, port);
        freeaddrinfo(res);
        return sock;
    }

    fprintf(stderr, "cannot connect.\n");
    freeaddrinfo(res);
    exit(1);
}