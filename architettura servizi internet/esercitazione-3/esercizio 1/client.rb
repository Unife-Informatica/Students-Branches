#!/usr/bin/env ruby

# Client rps, con lo stesso protocollo di client-td-connreuse.c: invia
# un'opzione per ps per riga (una riga vuota indica nessuna opzione) e stampa
# la risposta del Server fino alla riga "--- END REQUEST ---".

require 'socket'

END_REQUEST = "--- END REQUEST ---"

# scrivo subito su terminale i prompt stampati con print (senza "\n")
$stdout.sync = true

if ARGV.length != 2
  warn "Uso: ruby client.rb hostname porta"
  exit 1
end

begin
  # TCPSocket prova tutti gli indirizzi (IPv4 e IPv6) di hostname
  socket = TCPSocket.new ARGV[0], ARGV[1]

  loop do
    print "Inserisci opzione per ps (invio per nessuna opzione, '.' per terminare): "
    # gets restituisce nil se lo standard input è terminato
    line = $stdin.gets
    break if line.nil?

    option = line.chomp
    break if option == "."

    # invio l'opzione, seguita dal terminatore "\n"
    socket.write "#{option}\n"

    # stampo la risposta riga per riga, fino alla riga di fine risposta
    loop do
      response = socket.gets
      if response.nil?
        warn "Il server ha chiuso la connessione"
        exit 2
      end

      response = response.chomp
      break if response == END_REQUEST
      puts response
    end
  end

  socket.close
rescue SystemCallError, IOError => e
  warn "Errore: #{e.message}"
  exit 2
end
