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
    int err, sd, on, ns;
    pid_t pid;
    // controllo argomenti
    if (argc != 2)
    {
        fprintf(stderr, "[Error]: use %s port\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // ignoro signpipe
    signal(SIGPIPE, SIG_IGN);

    sigemptyset(&sa.sa_mask);
    // SA_RESTART evita di dover controllare esplicitamente se sigaction è stata interrotta da un segnale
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
            int pid_n1, pid_n2, pipe_n1n2[2], status;
            const char *end_request = "\n--- END REQUEST ---\n";
            rxb_t rxb;

            close(sd);

            // disabilito il gestore di SIGCHLD
            memset(&sa, 0, sizeof(sa));
            sigemptyset(&sa.sa_mask);
            sa.sa_handler = SIG_DFL;

            if (sigaction(SIGCHLD, &sa, NULL) == -1)
            {
                perror("signaction");
                exit(EXIT_FAILURE);
            }

            // inizializzo il buffer di ricezione
            rxb_init(&rxb, MAX_REQUEST_SIZE);

            while (1)
            {
                char categoria[MAX_REQUEST_SIZE];
                size_t categoria_len;

                // inizializzo il buffer categoria a zero in modo da essere sicuro che sia sempre null-terminated
                memset(categoria, 0, sizeof(categoria));
                categoria_len = sizeof(categoria) - 1;

                // se sono qui è perché ho letto un EOF.
                // significa che il client ha chiuso la connessione percui dealloco rxb.
                if (rxb_readline(&rxb, ns, categoria, &categoria_len) < 0)
                {
                    rxb_destroy(&rxb);
                    break;
                }

#ifdef USE_LIBUNISTRING
                if (u8_check((uint8_t *)categoria, categoria_len) != NULL)
                {
                    fprintf(stderr, "[Error]: request is not valid UTF-8!\n");
                    close(ns);
                    exit(EXIT_FAILURE)
                }
#endif

                // creo la pipe
                if (pipe(pipe_n1n2) < 0)
                {
                    perror("pipe");
                    exit(EXIT_FAILURE);
                }

                if ((pid_n1 = fork()) < 0)
                {
                    perror("fork");
                    exit(EXIT_FAILURE);
                }
                else if (pid_n1 == 0)
                {
                    // NIPOTE 1
                    close(ns);
                    close(pipe_n1n2[0]); // chiudo il lato di lettura di nipote 1

                    // rindirizzamento stdout
                    close(1);
                    if (dup(pipe_n1n2[1]) < 0)
                    {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(pipe_n1n2[1]);

                    execlp("grep", "grep", categoria, "test.txt", (char *)NULL);
                    perror("execlp grep");
                    exit(EXIT_FAILURE);
                }

                if ((pid_n2 = fork()) < 0)
                {
                    perror("seconda fork");
                    exit(EXIT_FAILURE);
                }
                else if (pid_n2 == 0)
                {
                    // NIPOTE 2

                    // chiudo il lato di scrittura di nipote 2
                    close(pipe_n1n2[1]);

                    // ridirezione stdin
                    // if (dup2(pipe_n1n2[0], STDIN_FILENO) == -1) {
                    //     perror("dup2");
                    //     exit(EXIT_FAILURE);
                    // }
                    // close(pipe_n1n2[0]);
                    close(0);
                    if (dup(pipe_n1n2[0]) < 0)
                    {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(pipe_n1n2[0]);

                    // ridireziono stdout
                    close(1);
                    if (dup(ns) < 0)
                    {
                        perror("dup");
                        exit(EXIT_FAILURE);
                    }
                    close(ns);

                    execlp("sort", "sort", "-r", "-n", (char *)NULL);
                    perror("execlp sort");
                    exit(EXIT_FAILURE);
                }

                // FIGLIO

                // chiudo i descrittori
                close(pipe_n1n2[0]);
                close(pipe_n1n2[1]);

                // attendo la terminazione dei figli
                waitpid(pid_n1, &status, 0);
                waitpid(pid_n2, &status, 0);

                if (write_all(ns, end_request, strlen(end_request)) < 0)
                {
                    perror("write");
                    exit(EXIT_FAILURE);
                }
            }
            // chiudo la socket
            close(ns);

            // termino il figlio
            exit(EXIT_SUCCESS);
        }

        // PADRE
        close(ns);
    }

    // chiuod la socket passiva
    close(sd);

    return 0;
}