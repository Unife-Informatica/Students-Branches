#!/usr/bin/env ruby

# Server rps, con lo stesso protocollo di server-concurrent-td-connreuse.c:
# per ogni riga ricevuta, contenente un'opzione per ps (o vuota, se l'utente
# non ne ha indicata alcuna), esegue ps e invia al Client il suo output,
# seguito dalla riga "--- END REQUEST ---". La connessione viene riusata per
# più richieste.

require 'socket'

MAX_REQUEST_SIZE = 64 * 1024
END_REQUEST = "\n--- END REQUEST ---\n"

def gestisci_connessione(connection)
  # gestisco le richieste finché il Client non chiude la connessione
  loop do
    # leggo al massimo MAX_REQUEST_SIZE byte più il terminatore "\n"
    line = connection.gets("\n", MAX_REQUEST_SIZE + 1)

    # se line è nil il Client ha chiuso la connessione; se manca il
    # terminatore la richiesta è incompleta o troppo lunga
    break unless line&.end_with?("\n")

    option = line.chomp

    # se l'opzione è vuota eseguo ps senza argomenti (passare a ps una
    # stringa vuota sarebbe un errore)
    command = option.empty? ? ["ps"] : ["ps", option]

    # eseguo ps con lo standard output rediretto sulla socket, come fa la dup
    # nel server C; system attende che il comando termini
    system(*command, out: connection)

    # comunico al Client la fine della risposta
    connection.write END_REQUEST
  end
rescue SystemCallError, IOError => e
  # un errore nella gestione di un singolo Client non deve far terminare il
  # server
  warn "Errore gestione richiesta: #{e.message}"
ensure
  connection.close
end

if ARGV.length != 1
  warn "Uso: ruby server.rb porta"
  exit 1
end

# TCPServer imposta automaticamente SO_REUSEADDR
server = TCPServer.new ARGV[0].to_i
loop do
  # gestisco ogni connessione in un thread separato, così il server può
  # servire più Client contemporaneamente (come fa la fork nel server C)
  Thread.new(server.accept) { |connection| gestisci_connessione(connection) }
end
