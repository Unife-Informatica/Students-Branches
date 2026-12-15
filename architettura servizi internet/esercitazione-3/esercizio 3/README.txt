LIBCNUNIFE - FRAMEWORK PER GLI ESERCIZI DI PROGRAMMAZIONE DI RETE IN C
=====================================================================

libcnunife non è una libreria completa, ma un piccolo insieme di funzioni
e un Makefile pronti all'uso per realizzare gli esercizi di
Architettura e Sviluppo Servizi Internet.


1. CONTENUTO
------------

  rxb.h, rxb.c
      Buffer di ricezione per leggere da una socket messaggi delimitati,
      per esempio linee di testo terminate da '\n' (rxb_readline).

  utils.h, utils.c
      write_all e read_all, che leggono/scrivono esattamente n byte
      ripetendo read/write quanto necessario, e portable_sendfile, che
      invia un intero file su una socket.

  simple_csexp.h, simple_csexp.c
      Lettura di messaggi in formato canonical S-expression semplificato,
      per esempio (5:hello3:abc). Richiede rxb.

  Makefile
      Compila tutti i programmi C e Java della cartella.

La documentazione di ogni funzione (parametri, valori restituiti, errori)
si trova nei file .h, che conviene leggere prima di usare il framework.


2. COME INIZIARE UN ESERCIZIO
-----------------------------

1) Copiate nella cartella dell'esercizio il Makefile e i moduli che vi
   servono (per esempio rxb.h, rxb.c, utils.h e utils.c). Nel repository
   del corso, al posto delle copie si usano link simbolici relativi:

       ln -s ../../libcnunife/rxb.c rxb.c

2) Scrivete i vostri programmi, per esempio client.c e server.c,
   includendo gli header dei moduli che usate:

       #include "rxb.h"
       #include "utils.h"

3) Compilate con:

       make

4) Eseguite i programmi dalla cartella build/debug:

       ./build/debug/server 50000
       ./build/debug/client localhost 50000

Non serve modificare il Makefile: ogni file .c che contiene la funzione
main (cioè una riga che inizia con "int main(") diventa automaticamente un
eseguibile con lo stesso nome (server.c -> build/debug/server). Gli altri
file .c sono considerati moduli: sia quelli del framework, sia eventuali
moduli vostri (per esempio protocollo.c). Tutti i moduli presenti nella
cartella vengono collegati a tutti i programmi. Ogni file .java diventa
invece un file .class nella cartella stessa.


3. USO DEL MAKEFILE
-------------------

  make            equivale a make debug
  make debug      compila in modalità debug
  make release    compila in modalità release
  make analyze    compila eseguendo l'analisi statica del codice
  make clean      cancella la cartella build e i file .class
  make dist       crea un archivio zip con il contenuto della cartella

Le diverse modalità usano cartelle separate (build/debug, build/release
e build/analyze), quindi si può passare da una all'altra senza dover
prima fare make clean.

Make ricompila solo i file modificati, tenendo conto anche degli header
inclusi: se modificate rxb.h, vengono ricompilati tutti i file che lo
includono.

Modalità debug (default)
    Compila con le informazioni di debug e con AddressSanitizer e
    UndefinedBehaviorSanitizer. I sanitizer interrompono il programma,
    mostrando un messaggio dettagliato, al primo accesso a memoria non
    valida (per esempio oltre la fine di un array) o al primo
    comportamento indefinito. È la modalità da usare durante lo sviluppo.
    Su OpenBSD, che non supporta i sanitizer, compila solo con le
    informazioni di debug.

Modalità release
    Compila con le ottimizzazioni e senza sanitizer, come si farebbe per
    il programma da mettere in produzione.

Modalità analyze
    Esegue l'analisi statica del codice, cioè cerca possibili errori
    (memory leak, uso di memoria già liberata, puntatori nulli, file
    descriptor non chiusi, ...) senza eseguire il programma. Ricompila
    sempre tutti i file.

    - Con gcc (versione 10 o successiva) usa l'opzione -fanalyzer del
      compilatore: i problemi trovati appaiono come warning durante la
      compilazione.

    - Con clang usa scan-build, che al termine indica come vedere i
      problemi trovati in un browser. scan-build va installato a parte:

          Debian/Ubuntu:  sudo apt install clang-tools
          macOS:          brew install llvm
          FreeBSD:        pkg install llvm

      Su macOS e su FreeBSD il Makefile trova scan-build anche se non è
      nel PATH. Altrimenti potete indicarne il percorso con la variabile
      SCAN_BUILD, per esempio make analyze SCAN_BUILD=/percorso/scan-build.

    Il compilatore usato è quello indicato dalla variabile CC (di default
    cc, che su Linux di solito è gcc e su macOS, FreeBSD e OpenBSD è
    clang). Per usare gcc
    su macOS, dopo averlo installato con brew install gcc:

        make analyze CC=gcc-15

    (sostituite 15 con la versione installata.)

    Attenzione: l'analisi statica può segnalare anche falsi positivi. Per
    esempio, gcc segnala come "leak" il file descriptor restituito da
    dup() nel classico schema close(1); dup(sd); prima di una exec.

Opzioni aggiuntive
    Per usare la libreria libunistring (gestione delle stringhe UTF-8)
    aggiungete USE_LIBUNISTRING=yes al comando, per esempio:

        make USE_LIBUNISTRING=yes
        make release USE_LIBUNISTRING=yes

    Il Makefile definisce la macro USE_LIBUNISTRING, che i programmi
    possono controllare con #ifdef, e collega la libreria, che si
    installa con:

        Debian/Ubuntu:  sudo apt install libunistring-dev
        macOS:          brew install libunistring
        FreeBSD:        pkg install libunistring
        OpenBSD:        pkg_add libunistring

Archivio
    make dist crea un archivio zip con tutto il contenuto della cartella,
    escluse la cartella build e i file generati. Il nome dell'archivio è
    ricavato dal nome della cartella e dalla data, per esempio
    "1 - Remote Head" -> remote_head_20261025.zip; si può cambiare con:

        make dist NAME=altro_nome

    zip segue i link simbolici, quindi l'archivio contiene i file veri e
    propri e si può usare anche senza la cartella libcnunife.


4. REQUISITI
------------

  - un compilatore C (gcc o clang) che supporti lo standard C17;
  - GNU make (va bene anche la versione 3.81 installata di serie su
    macOS);
  - javac, solo per compilare i programmi Java;
  - zip, solo per make dist.

Il framework funziona su Linux, macOS, FreeBSD e OpenBSD. Su Windows si
può usare WSL.

Su FreeBSD e OpenBSD il comando make di sistema non è GNU make e non
capisce il Makefile: installate GNU make e usate gmake al posto di make
(per esempio gmake, gmake release, gmake clean):

    FreeBSD:  pkg install gmake zip
    OpenBSD:  pkg_add gmake zip

Su OpenBSD portable_sendfile non usa sendfile(2), che quel sistema non
fornisce, ma un ciclo di read e write: il risultato è lo stesso.
