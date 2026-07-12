#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_BACKLOG 5
#define DEFAULT_PORT "8080"
#define BUFFER_SIZE 1024

static int listen_socket(char *port);

int main (int argc, char *argv[]) {
    struct sockaddr_storage addr;
    socklen_t addrlen = sizeof addr;
    char buf[BUFFER_SIZE];
        
    int server = listen_socket(argc > 1 ? argv[1] : DEFAULT_PORT);
    int sock = accept(server, (struct sockaddr*)&addr, &addrlen);
    if (sock < 0) {
        perror("accept failed.");
        exit(1);
    }

    fprintf(stdout, "client has connected. %s\n", inet_ntoa(((struct sockaddr_in*)&addr)->sin_addr));

    while (1) {
        ssize_t bytes_received = recv(sock, buf, sizeof(buf), 0);
        if (bytes_received < 0) {
            perror("recv failed.");
            break;
        } else if (bytes_received == 0) {
            fprintf(stderr, "connection closed by client.\n");
            break;
        }

        fprintf(stdout, "recv data: %s", buf);

        if (send(sock, buf, bytes_received, 0) < 0) {
            perror("send failed.");
            break;
        }
    }

    close(sock);
    close(server);
    fprintf(stdout, "closed server.\n");
    return 0;
}

static int listen_socket(char *port) {
    struct addrinfo hints, *res, *ai;
    int err;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_INET;          // IPv4
    hints.ai_socktype = SOCK_STREAM;    // TCP
    hints.ai_flags = AI_PASSIVE;

    if ((err = getaddrinfo(NULL, port, &hints, &res)) != 0) {
        fprintf(stderr, "%s\n", gai_strerror(err));
        exit(1);
    }

    for (ai = res; ai; ai->ai_next) {
        int sock = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (sock < 0) continue;

        if (bind(sock, ai->ai_addr, ai->ai_addrlen) < 0) {
            close(sock);
            continue;
        }

        if (listen(sock, MAX_BACKLOG) < 0) {
            close(sock);
            continue;
        }

        fprintf(stdout, "listening on %s\n", port);
        freeaddrinfo(res);
        return sock;
    }

    fprintf(stderr, "cannot listen socket.\n");
    exit(1);
}