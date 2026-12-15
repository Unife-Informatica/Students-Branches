#define _POSIX_C_SOURCE 200809L
#include <netdb.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#include "rxb.h"
#include "utils.h"

#define MAX_REQUEST_SIZE (64 * 1024)

int main(int argc, char **argv)
{
        struct addrinfo hints, *res, *ptr;
        int err, sd;
        rxb_t rxb;

        if (argc != 3) {
                fprintf(stderr, "Uso: %s <hostname> <porta>\n", argv[0]);
                exit(EXIT_FAILURE);
        }

        signal(SIGPIPE, SIG_IGN);

        memset(&hints, 0, sizeof(hints));
        hints.ai_family   = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;

        if ((err = getaddrinfo(argv[1], argv[2], &hints, &res)) != 0) {
                fprintf(stderr, "Errore risoluzione nome: %s\n", gai_strerror(err));
                exit(EXIT_FAILURE);
        }

        for (ptr = res; ptr != NULL; ptr = ptr->ai_next) {
                if ((sd = socket(ptr->ai_family, ptr->ai_socktype, ptr->ai_protocol)) < 0)
                        continue;
                if (connect(sd, ptr->ai_addr, ptr->ai_addrlen) == 0)
                        break;
                close(sd);
        }

        if (ptr == NULL) {
                fprintf(stderr, "Impossibile connettersi a %s:%s\n", argv[1], argv[2]);
                freeaddrinfo(res);
                exit(EXIT_FAILURE);
        }
        freeaddrinfo(res);

        rxb_init(&rxb, MAX_REQUEST_SIZE);

        for (;;) {
                char filename[4096];
                char pattern[4096];

                printf("Inserisci nome file ('.' per uscire): ");
                if (fgets(filename, sizeof(filename), stdin) == NULL)
                        break;

                if (strcmp(filename, ".\n") == 0)
                        break;

                printf("Inserisci stringa da cercare: ");
                if (fgets(pattern, sizeof(pattern), stdin) == NULL)
                        break;

                /* Invio entrambe le righe (fgets ha già incluso il '\n') */
                if (write_all(sd, filename, strlen(filename)) < 0 ||
                    write_all(sd, pattern, strlen(pattern)) < 0) {
                        perror("write_all richiesta");
                        break;
                }

                /* Leggo e stampo la risposta fino alla sentinella */
                for (;;) {
                        char response[MAX_REQUEST_SIZE];
                        size_t response_len;

                        memset(response, 0, sizeof(response));
                        response_len = sizeof(response) - 1;

                        if (rxb_readline(&rxb, sd, response, &response_len) < 0) {
                                fprintf(stderr, "Connessione chiusa dal server!\n");
                                rxb_destroy(&rxb);
                                close(sd);
                                exit(EXIT_FAILURE);
                        }

                        if (strcmp(response, "--- END REQUEST ---") == 0)
                                break;

                        /* Uso puts invece di printf(response) per evitare format-string bug */
                        puts(response);
                }
        }

        rxb_destroy(&rxb);
        close(sd);
        return 0;
}