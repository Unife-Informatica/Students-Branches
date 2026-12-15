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
    {
        continue;
    }
}

int main(int argc, char **argv)
{
    struct sigaction sa;
    struct addrinfo hints, *res;
    int err, sd, on, ns, pid;
    if (argc != 2) {
        fprintf(stderr, "[Errore]: %s porta\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    signal(SIGPIPE, SIG_IGN);

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sa.sa_handler = handler;

    if(sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if((err = getaddrinfo(NULL, argv[1], &hints, &res)) != 0) {
        fprintf(stderr, "[Errore]: setup indirizzo bind");
        exit(EXIT_FAILURE);
    }

    if((sd = socket(res->ai_family, res->ai_socktype, res->ai_protocol)) < 0) {
        perror("errore in socket");
        exit(EXIT_FAILURE);
    }

    on = 1;
    if(setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    if(bind(sd, res->ai_addr, res->ai_addrlen) < 0) {
        perror("errore in bind");
        exit(EXIT_FAILURE);
    }

    while(1) {
        printf("Server in ascolto...");

        if((ns = accept(sd, NULL, NULL)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if((pid = fork()) < 0) {
            perror("fork");
            exit(EXIT_FAILURE);
        } else if (pid == 0) {
            rxb_t rxb;

            close(sd);

            memset(&sa, 0, sizeof(sa));
            sigemptyset(&sa.sa_mask);
            sa.sa_handler = SIG_DFL;
            if(sigaction(SIGCHLD, &sa, NULL) == -1) {
                perror("sigaction");
                exit(EXIT_FAILURE);
            }

            rxb_init(&rxb, 64 * 1024);
            
            while(1) {
                int fd, cc, pid_n1, pid_n2, pipe_n1n2[2], status;
                char template[256], message[1024], *regione, *N;
                off_t file_size;
                char **strings;
                size_t strings_len;

                cc = simple_csexp_read_message(&rxb, ns, &strings, &strings_len);
                if(cc < 0 || strings_len != 0) {
                    fprintf(stderr, "[Errore]: errore lettura messaggio da socket\n");
                    exit(EXIT_FAILURE);
                }

                if(strcmp(strings[0], "fine") == 0) {
                    printf("connessione chiusa");
                    break;
                }

                regione = strings[0];
                N = strings[1];

                strcpy(template, "/tmp/bollettino_neve-XXXXXX");
                fd = mkstemp(template);
                if(fd < 0) {
                    perror("mkstemp");
                    exit(EXIT_FAILURE);
                }

                if(pipe(pipe_n1n2) < 0) {
                    perror("pipe");
                    exit(EXIT_FAILURE);
                }

                if((pid_n1 = fork()) < 0) {
                    perror("seconda fork");
                    exit(EXIT_FAILURE);
                } else if(pid_n1 == 0) {
                    close(fd);
                    close(ns);
                    close(pipe_n1n2[0]);

                    close(1);
                    if(dup(pipe_n1n2[1]) < 0) {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(pipe_n1n2[1]);

                    char file_name[256];
                    snprintf(file_name, sizeof(file_name), "/var/local/bollettino_neve/%s.txt", regione);
                    execlp("sort", "sort", "-t", ",", "-k3,3nr", file_name, (char *)NULL);
                    perror("exelp");
                    exit(EXIT_FAILURE);
                }

                if((pid_n2 = fork()) < 0) {
                    perror("seconda fork");
                    exit(EXIT_FAILURE);
                } else if (pid_n2 == 0) {
                    close(ns);

                    // aggancio la pipe allo stdin
                    close(0);
                    if(dup(pipe_n1n2[0]) < 0) {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(pipe_n1n2[0]);
                    
                    // aggancio lo stdout al file
                    close(1);
                    if(dup(fd) < 0) {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(fd);

                    execlp("head", "head", "-n", N, (char *)NULL);
                    perror("execlp");
                    exit(EXIT_FAILURE);
                }

                for(int i = 0; i < strings_len; i++) {
                    free(strings[i]);
                }
                free(strings);

                close(pipe_n1n2[0]);
                close(pipe_n1n2[1]);

                waitpid(pid_n1, &status, 0);
                waitpid(pid_n2, &status, 0);

                file_size = lseek(fd, 0, SEEK_END);
                if(file_size < 0) {
                    perror("lseek");
                    exit(EXIT_FAILURE);
                }

                if(file_size == 0) {
                    cc = write(ns, "()", 2);
                    if(cc <= 0) {
                        perror("write");
                        exit(EXIT_FAILURE);
                    }
                } else {
                    snprintf(message, sizeof(message), "(%ld:", file_size);

                    cc = write_all(ns, message, strlen(message));
                    if(cc <= 0) {
                        perror("write");
                        exit(EXIT_FAILURE);
                    }

                    cc = portable_sendfile(fd, ns);
                    if(cc < 0) {
                        perror("sendfile");
                        exit(EXIT_FAILURE);
                    }

                    cc = write(ns, ")", 1);
                    if(cc <= 0) {
                        perror("write");
                        exit(EXIT_FAILURE);
                    }
                }

                unlink(template);
                close(fd);
            }
            close(ns);
            exit(EXIT_SUCCESS);
        }
        close(ns);
    }
    return 0;
}