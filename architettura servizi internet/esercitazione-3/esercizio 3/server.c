#define _POSIX_C_SOURCE 200809L
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "rxb.h"
#include "utils.h"

#define MAX_REQUEST_SIZE (64 * 1024)

/* Gestore SIGCHLD per evitare processi zombie nel padre */
void handler(int signo)
{
        int status;
        (void)signo; /* Evita warning -Wunused-parameter */

        while (waitpid(-1, &status, WNOHANG) > 0)
                continue;
}

int main(int argc, char **argv)
{
        struct addrinfo hints, *res;
        struct sigaction sa;
        int err, sd, ns, pid, on;

        if (argc != 2) {
                fprintf(stderr, "Uso: %s <porta>\n", argv[0]);
                exit(EXIT_FAILURE);
        }

        /* 1. Ignoro SIGPIPE per non terminare se un client chiude bruscamente */
        signal(SIGPIPE, SIG_IGN);

        /* 2. Installo gestore SIGCHLD con SA_RESTART per accept() */
        sigemptyset(&sa.sa_mask);
        sa.sa_flags   = SA_RESTART;
        sa.sa_handler = handler;
        if (sigaction(SIGCHLD, &sa, NULL) == -1) {
                perror("sigaction");
                exit(EXIT_FAILURE);
        }

        /* 3. Preparo socket passiva (IPv4/IPv6 dual-stack) */
        memset(&hints, 0, sizeof(hints));
        hints.ai_family   = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_flags    = AI_PASSIVE;

        if ((err = getaddrinfo(NULL, argv[1], &hints, &res)) != 0) {
                fprintf(stderr, "Errore getaddrinfo: %s\n", gai_strerror(err));
                exit(EXIT_FAILURE);
        }

        if ((sd = socket(res->ai_family, res->ai_socktype, res->ai_protocol)) < 0) {
                perror("socket");
                exit(EXIT_FAILURE);
        }

        on = 1;
        if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
                perror("setsockopt");
                exit(EXIT_FAILURE);
        }

        if (bind(sd, res->ai_addr, res->ai_addrlen) < 0) {
                perror("bind");
                exit(EXIT_FAILURE);
        }
        freeaddrinfo(res);

        if (listen(sd, SOMAXCONN) < 0) {
                perror("listen");
                exit(EXIT_FAILURE);
        }

        /* 4. Ciclo principale di accettazione connessioni */
        for (;;) {
                printf("Server in ascolto sulla porta %s...\n", argv[1]);

                if ((ns = accept(sd, NULL, NULL)) < 0) {
                        perror("accept");
                        exit(EXIT_FAILURE);
                }

                if ((pid = fork()) < 0) {
                        perror("fork");
                        exit(EXIT_FAILURE);
                } else if (pid == 0) {
                        /* --- PROCESSO FIGLIO (gestisce un singolo client) --- */
                        const char *end_request = "\n--- END REQUEST ---\n";
                        rxb_t rxb;
                        char filename[4096];
                        char pattern[4096];

                        close(sd); /* Il figlio non accetta nuove connessioni */

                        /* Ripristino SIGCHLD a default per poter usare wait() sul nipote */
                        memset(&sa, 0, sizeof(sa));
                        sigemptyset(&sa.sa_mask);
                        sa.sa_handler = SIG_DFL;
                        if (sigaction(SIGCHLD, &sa, NULL) == -1) {
                                perror("sigaction SIG_DFL");
                                exit(EXIT_FAILURE);
                        }

                        /* Inizializzo il buffer di ricezione della libreria libcnunife */
                        rxb_init(&rxb, MAX_REQUEST_SIZE);

                        for (;;) {
                                size_t filename_len, pattern_len;
                                int pid2, status;

                                /* Lettura riga 1: nome file */
                                memset(filename, 0, sizeof(filename));
                                filename_len = sizeof(filename) - 1;
                                if (rxb_readline(&rxb, ns, filename, &filename_len) < 0) {
                                        /* EOF o errore: il client ha chiuso */
                                        break;
                                }

                                /* Lettura riga 2: stringa da cercare */
                                memset(pattern, 0, sizeof(pattern));
                                pattern_len = sizeof(pattern) - 1;
                                if (rxb_readline(&rxb, ns, pattern, &pattern_len) < 0) {
                                        fprintf(stderr, "Richiesta incompleta dal client\n");
                                        break;
                                }

                                /* Genero un nipote per eseguire grep senza sovrascrivere il figlio */
                                if ((pid2 = fork()) < 0) {
                                        perror("fork nipote");
                                        exit(EXIT_FAILURE);
                                } else if (pid2 == 0) {
                                        /* --- PROCESSO NIPOTE --- */
                                        /* Ridireziono sia stdout (1) che stderr (2) sulla socket ns */
                                        if (dup2(ns, STDOUT_FILENO) < 0) {
                                                perror("dup2 stdout");
                                                exit(EXIT_FAILURE);
                                        }
                                        if (dup2(ns, STDERR_FILENO) < 0) {
                                                perror("dup2 stderr");
                                                exit(EXIT_FAILURE);
                                        }
                                        close(ns);

                                        /* Eseguo grep -n <pattern> <filename> */
                                        execlp("grep", "grep", "-n", pattern, filename, (char *)NULL);
                                        perror("execlp grep");
                                        exit(EXIT_FAILURE);
                                }

                                /* Il figlio attende la terminazione del nipote grep */
                                wait(&status);

                                /* Invio il delimitatore di fine risposta */
                                if (write_all(ns, end_request, strlen(end_request)) < 0) {
                                        perror("write_all end_request");
                                        break;
                                }
                        }

                        rxb_destroy(&rxb);
                        close(ns);
                        exit(EXIT_SUCCESS);
                }

                /* --- PROCESSO PADRE --- */
                close(ns); /* Il padre chiude la socket attiva e torna ad accept() */
        }

        close(sd);
        return 0;
}