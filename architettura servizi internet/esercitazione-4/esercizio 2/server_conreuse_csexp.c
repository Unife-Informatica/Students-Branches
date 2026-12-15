#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#ifdef USE_LIBUNISTRING
#include <unistr.h> /* per libunistring */
#endif
#include "utils.h"
#include "rxb.h"
#include "simple_csexp.h"

#define MAX_REQUEST_SIZE (64 * 1024)

void handler(int sign)
{
    int status;
    (void)sign;
    while (waitpid(-1, &status, WNOHANG) > 0)
        continue;
}

int main(int argc, char **argv)
{
    struct sigaction sa;
    struct addrinfo hints, *res;
    int pid, on, err, sd, ns;
    char *file_path = "./magazzino.txt";
    if (argc != 2)
    {
        fprintf(stdout, "[Error]: uso %s port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    signal(SIGPIPE, SIG_IGN);

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sa.sa_handler = handler;
    if (sigaction(SIGCHLD, &sa, NULL) == -1)
    {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if ((err = getaddrinfo(NULL, argv[1], &hints, &res)) != 0)
    {
        fprintf(stderr, "[Error]: setup bind address: %s\n", gai_strerror(err));
        exit(EXIT_FAILURE);
    }

    if ((sd = socket(res->ai_family, res->ai_socktype, res->ai_protocol)) < 0)
    {
        fprintf(stderr, "[Error]: socket creation\n");
        exit(EXIT_FAILURE);
    }

    on = 1;
    // configura la socket per permettere il riutilizzo di indirizzo IP e porta
    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0)
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    if (bind(sd, res->ai_addr, res->ai_addrlen) < 0)
    {
        perror("bind error");
        exit(EXIT_FAILURE);
    }

    freeaddrinfo(res);

    if (listen(sd, SOMAXCONN) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // attendo i client
    while (1)
    {
        printf("Server listening...\n");

        if ((ns = accept(sd, NULL, NULL)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // genero il figlio che mi andrà a gestire la connessione
        if ((pid = fork()) < 0)
        {
            perror("fork");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0)
        {
            rxb_t rxb;

            close(sd);

            memset(&sa, 0, sizeof(sa));
            sigemptyset(&sa.sa_mask);
            sa.sa_handler = SIG_DFL;

            if (sigaction(SIGCHLD, &sa, NULL) == -1)
            {
                perror("signaction");
                exit(EXIT_FAILURE);
            }

            rxb_init(&rxb, MAX_REQUEST_SIZE);

            while(1) {
                int fd, cc, status;
                char **strings, template[256], *name, *year;
                size_t strings_len;
                pid_t pid;

                cc = simple_csexp_read_message(&rxb, ns, &strings, &strings_len);
                if(cc < 0 || strings_len != 1) {
                    fprintf(stderr, "[Error]: errore nella lettura del messaggio");
                    exit(EXIT_FAILURE);
                }

                name = strings[0];
                year = strings[1];

                strcpy(template, "/tmp/verifica-disponibilità-vini-XXXXXX");
                fd = mkstemp(template);
                if(fd < 0) {
                    perror("mkstemp");
                    exit(EXIT_FAILURE);
                }

                if((pid = fork()) < 0) {
                    perror("pipe");
                    exit(EXIT_FAILURE);
                } else if(pid == 0) {
                    close(ns);
                    
                    close(1);
                    if(dup(fd) < 0) {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(fd);

                    execlp("cut", "cut", "-d", "','", "-f1,3", "vini.txt");
                    perror("execlp");
                    exit(EXIT_FAILURE);
                }

                waitpid(pid, &status, 0);

                // invia file
            }
        }
    }
}