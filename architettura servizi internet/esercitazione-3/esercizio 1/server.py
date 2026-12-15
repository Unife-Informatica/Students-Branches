#!/usr/bin/env python3

# Server rps, con lo stesso protocollo di server-concurrent-td-connreuse.c:
# per ogni riga ricevuta, contenente un'opzione per ps (o vuota, se l'utente
# non ne ha indicata alcuna), esegue ps e invia al Client il suo output,
# seguito dalla riga "--- END REQUEST ---". La connessione viene riusata per
# più richieste.

import socket
import subprocess
import sys
import threading

MAX_REQUEST_SIZE = 64 * 1024
END_REQUEST = b"\n--- END REQUEST ---\n"


def gestisci_connessione(conn, addr):
    # with chiude automaticamente la socket, anche in caso di errore;
    # makefile permette di leggere dalla socket una riga alla volta
    with conn, conn.makefile("rb") as net_in:
        try:
            # gestisco le richieste finché il Client non chiude la
            # connessione
            while True:
                # leggo al massimo MAX_REQUEST_SIZE byte più il terminatore
                line = net_in.readline(MAX_REQUEST_SIZE + 1)

                # se line è vuota il Client ha chiuso la connessione; se
                # manca il terminatore la richiesta è incompleta o troppo
                # lunga
                if not line.endswith(b"\n"):
                    break

                option = line[:-1].decode("utf-8")

                # se l'opzione è vuota eseguo ps senza argomenti (passare a
                # ps una stringa vuota sarebbe un errore)
                command = ["ps", option] if option else ["ps"]

                # eseguo ps con lo standard output rediretto sulla socket,
                # come fa la dup nel server C, e attendo che termini
                subprocess.run(command, stdout=conn)

                # comunico al Client la fine della risposta
                conn.sendall(END_REQUEST)
        except (OSError, UnicodeDecodeError) as e:
            # un errore nella gestione di un singolo Client non deve far
            # terminare il server
            print(f"Errore gestione richiesta da {addr}: {e}", file=sys.stderr)


# python3 server.py  porta
#                    sys.argv[1]
if len(sys.argv) != 2:
    print("Uso: python3 server.py porta", file=sys.stderr)
    sys.exit(1)

# create_server crea la socket, imposta SO_REUSEADDR, effettua la bind e la
# mette in ascolto
with socket.create_server(("", int(sys.argv[1]))) as ss:
    while True:
        conn, addr = ss.accept()
        # gestisco ogni connessione in un thread separato, così il server può
        # servire più Client contemporaneamente (come fa la fork nel server C)
        threading.Thread(target=gestisci_connessione, args=(conn, addr), daemon=True).start()
