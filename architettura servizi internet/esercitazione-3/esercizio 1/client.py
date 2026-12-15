#!/usr/bin/env python3

# Client rps, con lo stesso protocollo di client-td-connreuse.c: invia
# un'opzione per ps per riga (una riga vuota indica nessuna opzione) e stampa
# la risposta del Server fino alla riga "--- END REQUEST ---".

import socket
import sys

END_REQUEST = "--- END REQUEST ---"

# python3 client.py  hostname     porta
#                    sys.argv[1]  sys.argv[2]
if len(sys.argv) != 3:
    print("Uso: python3 client.py hostname porta", file=sys.stderr)
    sys.exit(1)

host, port = sys.argv[1], int(sys.argv[2])

try:
    # create_connection prova tutti gli indirizzi (IPv4 e IPv6) di host
    with socket.create_connection((host, port)) as s, s.makefile("rb") as net_in:
        while True:
            # input restituisce la riga inserita dall'utente senza "\n" e
            # solleva EOFError se lo standard input è terminato
            try:
                option = input("Inserisci opzione per ps (invio per nessuna opzione, '.' per terminare): ")
            except EOFError:
                break

            if option == ".":
                break

            # invio l'opzione, seguita dal terminatore "\n"
            s.sendall(option.encode("utf-8") + b"\n")

            # stampo la risposta riga per riga, fino alla riga di fine
            # risposta
            while True:
                line = net_in.readline()
                if not line:
                    print("Il server ha chiuso la connessione", file=sys.stderr)
                    sys.exit(2)

                line = line.decode("utf-8").rstrip("\n")
                if line == END_REQUEST:
                    break
                print(line)
except OSError as e:
    print(f"Errore: {e}", file=sys.stderr)
    sys.exit(2)
