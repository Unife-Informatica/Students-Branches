---
title: "Appunti Terzo Classwork"
author: "Pietro Peerani"
---

# Token Ring - IEEE 802.5

![token ring](images/terzo-classwork_20261118095540374.png)

È stato introdotto da IBM nel 1984 e standardizzato come IEEE 802.5. Utilizza un frame di 3 byte chiamato *token* che viene passato attraverso un anello logico composto da workstation e server. Il passaggio del token è un metodo di accesso deterministico che fornisce un accesso equo per tutte le stazioni ed elimina completamente le collisioni.

Dalla figura si può notare un grosso problema tipico degli anelli fisici puri: se il cavo si interrompe in un qualsiasi punto o una macchina si guasta, l'intero ring si interrompe e la comunicazione diviene impossibile. Per superare tale ostacolo è stata adottata una nuova architettura basata su un concentratore chiamato **wire center**, più comunemente noto come **MAU (*Multistation Access Unit*)**. 

L'introduzione del MAU separa la struttura fisica del cablaggio dal funzionamento del protocollo:

- **Topologia fisica a stella:** tutte le stazioni sono collegate centralmente al wire center tramite cavi dedicati (con doppia linea di trasmissione e ricezione per garantire il flusso dei dati in ingresso e in uscita), facilitando la gestione e l'espansione del cablaggio.
- **Topologia logica ad anello:** internamente, il MAU instrada i segnali in modo che il token continui a passare sequenzialmente da una stazione all'altra, mantenendo intatto il comportamento ad anello.

All'interno del wire center sono presenti dei **relè** che vengono automaticamente attivati quando la stazione a cui fanno riferimento si guasta o viene scollegata, producendo il **bypass** della stazione stessa ed evitando così la caduta dell'intera rete. Inoltre, più MAU possono essere collegati tra loro in cascata tramite le porte *Ring In* e *Ring Out* per ampliare l'anello logico.

La tecnologia Token Ring è diventata ampiamente utilizzata, in particolare in ambiente aziendale, ma è stata gradualmente rimpiazzata dalle nuove generazioni di Ethernet.

## Confronto con Ethernet

Sono entrambe tecnologie utilizzate per collegare più computer all'interno di una rete LAN. La differenza principale riguarda il modo in cui i computer comunicano e si dividono il canale di trasmissione.
Nel modello token ring a differenza dell'ethernet il computer deve attendere la ricezione di un token prima di trasmettere. Questa pratica permette di ridurre le collisioni a zero.
Nonostante ciò Ethernet ha avuto più successo principalmente per 3 motivi:

1. costo inferiore
2. maggiore semplicità
3. grazie ai cavi a doppino intrecciato e degli switch, Ethernet è diventata più conveniente e veloce.

## Processo

Il processo di trasmissione dei dati opera come segue:

1. il token passa continuamente da una macchina all'altra nell'anello. Finché è libero permette a un computer di trasmettere.
2. quando un computer vuole inviare un messaggio intercetta il token libero, lo contrassegna come occupato e inserisce al suo interno i dati da trasmettere e l'indirizzo del destinatario.
3. il frame passa da una macchina all'altra. Ogni computer controlla l'indirizzo del destinatario. Se non è il destinatario inoltra il pacchetto al computer successivo.
4. quando il pacchetto raggiunge il computer destinatario, quest'ultimo copia i dati e modifica il frame per segnalare che il messaggio è stato ricevuto e copiato.
5. il pacchetto continua a circolare fino a raggiungere nuovamente il computer che lo aveva inviato. Il mittente controlla i bit di stato per verificare se il destinatario ha ricevuto e copiato correttamente il messaggio.
6. il mittente rimuove i dati e lo rende nuovamente disponibile.

Tutto questo meccanismo è supervisionato da una stazione detta **Active Monitor** che ha il compito di risolvere eventuali situazioni anomale.

L'interfaccia sul ring delle stazioni può operare in due modalità:

- ascolto: la stazione copia il bit che riceve in ingresso sull'uscita
- trasmissione: in cui la stazione interrompe il ring e inserisce nell'anello il frame che deve inviare

## Frames

### Token

Il token IEEE 802.5 è composto da 3 byte (24 bit).

\begin{center}
\begin{tikzpicture}

% Dimensioni
\def\w{3.6}
\def\h{1.5}
\def\gap{0.07}

% Primo byte - SD
\fill[blue!80!cyan, rounded corners=3pt]
    (0,0) rectangle (\w,\h);

\node[white, font=\sffamily\bfseries\Large]
    at (\w/2,1.08) {8 bit};

\node[white, font=\sffamily\small]
    at (\w/2,0.35) {SD};

% Secondo byte - AC
\fill[teal!80!green, rounded corners=3pt]
    (\w+\gap,0) rectangle (2*\w+\gap,\h);

\node[white, font=\sffamily\bfseries\Large]
    at (1.5*\w+\gap,1.08) {8 bit};

\node[white, font=\sffamily\small]
    at (1.5*\w+\gap,0.35) {AC};

% Terzo byte - ED
\fill[violet!85, rounded corners=3pt]
    (2*\w+2*\gap,0) rectangle (3*\w+2*\gap,\h);

\node[white, font=\sffamily\bfseries\Large]
    at (2.5*\w+2*\gap,1.08) {8 bit};

\node[white, font=\sffamily\small]
    at (2.5*\w+2*\gap,0.35) {ED};

\end{tikzpicture}
\end{center}

- `SD`: indica l'inizio del token
- `AC`: contiene le informazioni di controllo priorità
- `ED`: indica la fine del token

#### Access Control (AC)

\begin{center}
\begin{tikzpicture}
\matrix[
    matrix of nodes,
    nodes={
        minimum width=1.2cm,
        minimum height=0.5cm,
        inner sep=0pt,
        text=white,
        font=\sffamily\bfseries\small,
        rounded corners=2pt,
        anchor=center
    },
    column sep=1pt
] {
    |[fill=blue!75!black]| P0 &
    |[fill=blue!75!black]| P1 &
    |[fill=blue!75!black]| P2 &
    |[fill=teal!75!black]| T &
    |[fill=orange!85!black]| M &
    |[fill=gray!65!blue]| R0 &
    |[fill=gray!65!blue]| R1 &
    |[fill=gray!65!blue]| R2 \\
};
\end{tikzpicture}
\end{center}

- `P0`, `P1`, `P2`: indicano la priorità del token o del pacchetto.
- `T`: distingue un token da un pacchetto (T=0 token libero, T=1 pacchetto).
- `M`: è usato da una particolare stazione denominata Monitor Station per evitare che il frame continui a circolare indefinitivamente sul ring.
- `R0`, `R1`, `R2`: bit che permettono la prenotazione del token con una priorità.

### Frame

Una stazione che rileva il token ed ha qualcosa da trasmettere, verifica che il frame da spedire abbia priorità maggiore o uguale a quella del token, dunque, in caso affermativo modifica il bit `T`, modificando il token in un frame dati, e successivamente accoda il frame rispettando il formato:

\begin{center}
\begin{tikzpicture}
\matrix[
    matrix of nodes,
    nodes={
        minimum height=0.6cm,
        inner sep=2pt,
        outer sep=0pt,
        text=white,
        font=\sffamily\bfseries\small,
        rounded corners=2pt,
        anchor=center,
        align=center
    },
    row 2/.style={
        nodes={
            text=black,
            font=\sffamily\scriptsize,
            minimum height=0.35cm,
            text height=1.5ex,
            text depth=0.25ex,
            inner sep=1pt
        }
    },
    column sep=1.5pt,
    row sep=3pt
] {
    |[fill=blue!75!black, minimum width=0.95cm]| SD &
    |[fill=teal!75!black, minimum width=0.95cm]| AC &
    |[fill=red!65!black, minimum width=0.95cm]| FC &
    |[fill=blue!75!black, minimum width=1.55cm]| DA &
    |[fill=blue!75!black, minimum width=1.55cm]| SA &
    |[fill=gray!65!blue, minimum width=1.85cm]| RI &
    |[fill=teal!75!black, minimum width=2.45cm]| INFO &
    |[fill=orange!85!black, minimum width=1.25cm]| FCS &
    |[fill=blue!75!black, minimum width=0.95cm]| ED &
    |[fill=orange!85!black, minimum width=0.95cm]| FS \\

    1 byte &
    1 byte &
    1 byte &
    6 byte &
    6 byte &
    0--30 byte &
    Variabile &
    4 byte &
    1 byte &
    1 byte \\
};
\end{tikzpicture}
\end{center}

- FC: è un byte che identifica la tipologia del frame
- DA: indirizzo MAC del destinatario
- SA: indirizzo MAC del mittente
- RI: è un campo opzionale che può raggiungere i 30 byte e viene utilizzato quando il mittente specifica il percorso che il frame deve seguire attraverso i bridge della rete
- INFO: contiene i dati veri e propri
- FCS: contiene un valore di controllo calcolato mediante un algoritmo CRC.
- FS: posto dopo l'ED (non coperto dal CRC), viene aggiornato lungo il percorso per indicare se il destinatario ha riconosciuto l'indirizzo (AR) e copiato il frame (FC).

Il frame inviato, percorrerà tutto l’anello fino a tornare alla stazione trasmittente che avrà il compito di estrarlo dal ring, e reinserire il token nel caso in cui non ha più nulla da trasmettere oppure è scaduto il **THT** (Token Holding Time), e dunque deve necessariamente passare il token.

## Monitor Station

Per ogni anello vi è una stazione che monitora il funzionamento del ring. Se tale stazione si guasta è previsto un meccanismo che permette ad un'altra workstation di diventare monitor station. Questa stazione si occupa di risolvere tutte le condizioni di malfunzionamento del ring:

- controllare che il token non venga perso (es. a causa di disturbi)
- ricerca di eventuali interruzioni del ring
- eliminazione di frame che circolano indefinitivamente sul ring

## Valutazione delle prestazioni

Vengono valutate le prestazioni del protocollo, con particolare determinazione del massimo throughput ottenibile. A tal fine viene introdotto il cosiddetto fattore $a$, definito come:

$$a=\frac{\text{tempo di propagazione}}{\text{tempo di trasmissione}}$$

Il fattore $a$ indica la lunghezza del mezzo di trasmissione espressa in messaggi. 

Si possono avere due casi:

- Se $a<1$, normalizzo il tempo rispetto al tempo di trasmissione. Assumendo che il tempo di trasmissione di un pacchetto è pari a $1$, la sequenza di eventi è:
	1. La stazione 1 inizia a trasmettere nell’istante $t_0$.
	2. La stazione 2 inizia a ricevere all’istante $t_0+a$.
	3. La trasmissione è completata nell’istante $t_0+1$.
	4. La ricezione è completata nell’istante $t_0+a+1$.
- Viceversa se $a>1$ la sequenza di eventi è:
	1. La stazione 1 inizia a trasmettere nell’istante $t_0$.
	2. La trasmissione è completata nell’istante $t_0+1$.
	3. La stazione 2 inizia a ricevere all’istante $t_0+a$.
	4. La ricezione è completata nell’istante $t_0+a+1$.
	5. Le altre stazioni possono iniziare la trasmissione di un altro messaggio.

In ogni caso, il tempo totale per un ciclo è $1+a$, mentre il tempo di trasmissione è $1$; l’utilizzazione sarà dunque pari a:

$$U=\frac{1}{1+a}$$

![comunicazione token ring](images/terzo-classwork_20261119143430405.png){ height=250px }

Nel caso più generale si può immaginare che dopo che la stazione sender ha rilasciato il token, ci potrà essere una delle altre stazioni che potrà utilizzarlo. Diventa fondamentale la distinzione fra i due casi, perché nel valutare il tempo di ciclo bisogna aggiungere al tempo di propagazione del token fra la stazione e quella successiva, un tempo che nel primo caso è $a$ mentre nel secondo è $1$.

Si valuta il massimo throughput ottenibile nelle LAN supponendo che vi siano $N$ stazioni connesse.

### Token Passing

Nel protocollo Token Ring, con il passare del tempo, sull’anello transitano sia frame di dati sia token. Si definisce ciclo la successione di un singolo frame e di un token. Si definiscono:

- $C$ = tempo medio per un ciclo
- $t_{frame}$ = tempo medio di trasmissione di un frame di dati
- $t_{token}$ = tempo medio di passaggio del token

Il rate medio di ciclo è dato dall'inverso di $C$ e si ha:

$$\frac{1}{C} = \frac{1}{t_{token} + t_{frame}}$$

Indicando con $S$ il throughput della rete locale normalizzo rispetto alle capacità del sistema:

$$S=\frac{t_{frame}}{t_{frame}+t_{token}} = \frac{t_{frame}}{C}$$

$S$ rappresenta dunque la funzione di tempo che è spesa dal sistema per trasmettere i dati.

Ricordando che il tempo è normalizzato, cioè il tempo di trasmissione del pacchetto è unitario, mentre il tempo di propagazione è indicato con $a$:

Sia $a>1$, la stazione trasmette il pacchetto nell'istante $t_0$, inizia a ricevere all'istante $t_0+a$, e completa la trasmissione all'instante $t_0+1$. La stazione quindi emette un nuovo token, che richiede un tempo pari ad $\frac{a}{N}$ per raggiungere la stazione successiva. Un ciclo richiede un tempo pari a:

$$C = 1 + \frac{a}{N} \quad \Longrightarrow \quad S = \frac{1}{1+\frac{a}{N}}$$

Sia $a<1$, la stazione trasmette nell’istante $t_0$, completa la trasmissione all’istante $t_0+1$, e riceve il pacchetto spedito all’istante $t_0+a$. A questo punto, emette il token che raggiungerà la stazione successiva dopo un tempo pari ad $\frac{a}{N}$. Il tempo di ciclo è dunque:

$$C=a+\frac{a}{N} \quad \Longrightarrow \quad S=\frac{1}{a\big(1+\frac{1}{N}\big)}$$

Considerando i risultati:

$$S =
\begin{cases}
\dfrac{1}{1+\dfrac{a}{N}} & a < 1 \\[10pt]
\dfrac{1}{a\left(1+\dfrac{1}{N}\right)} & a > 1
\end{cases}$$

# Real Time Protocol (RTP)

RTP  è un protocollo e rappresenta un valido supporto per il trasferimento di dati in tempo reale, come ad esempio flussi audio e video. I servizi forniti da RTP sono essenzialmente i seguenti:

1. identificazione del payload type
2. sequence numbering
3. timestamping
4. monitoring

Le applicazioni tipicamente pongono RTP sopra UDP. Il trasferimento di dati verso molteplici destinazioni avviene con una distribuzione multicast.
È da notare che questo protocollo non prevede **nessun meccanismo che assicuri una corretta trasmissione** o che garantisca la qualità del servizio, in quanto questo e' compito degli strati più bassi. Inoltre **non si interessa direttamente di un errato ordine di consegna** dei pacchetti. I numeri di sequenza inclusi da RTP permettono al ricevente di ricostruire la sequenza.

Lo standard è diviso in due parti strettamente legate:

1. Real Time Transport Protocol (RTP): per trasportare i dati con proprietà temporali;
2. RTP Control Protocol (RTCP): per monitorare la qualità del servizio e fornire informazioni sui partecipanti di una sessione.

\begin{figure}[H]
    \centering
    \begin{tikzpicture}[font=\normalsize]

        % Dimensioni del protocol stack
        \def\W{8}
        \def\H{4}
        \def\h{1.4}

        % Contorno esterno
        \draw[line width=0.9pt] (0,0) rectangle (\W,\H);

        % Divisioni orizzontali
        \draw[line width=0.7pt] (0,2.6) -- (\W,2.6);
        \draw[line width=0.7pt] (0,1.3) -- (\W,1.3);

        % Divisione verticale tra RTP e RTCP
        \draw[line width=0.7pt] (4,2.6) -- (4,4);

        % Etichette
        \node at (2,3.3) {RTP};
        \node at (6,3.3) {RTCP};
        \node at (4,1.95) {UDP};
        \node at (4,0.65) {IP};

    \end{tikzpicture}
\end{figure}

## Esempi d'impiego

In una conferenza audio/video entrambi i media sono trasmessi come sessioni RTP separate e i pacchetti RTCP relativi usano due differenti coppie di porte UDP. Le sessioni RTP audio e video non sono perciò accoppiate tra loro per permettere ai partecipanti di ricevere soltanto uno dei due media a loro scelta. Nonostante questo è possibile sincronizzare il playback usando le informazioni di temporizzazione trasportate nei pacchetti RTCP.

\begin{figure}[H]
\centering
\begin{tikzpicture}[
    app/.style={
        circle,
        draw=blue!55!black,
        fill=blue!5,
        line width=1.2pt,
        minimum size=2.5cm,
        align=center,
        font=\small
    },
    multicast/.style={
        rectangle,
        rounded corners=7pt,
        draw=black!75,
        fill=gray!10,
        line width=1.4pt,
        minimum width=3.6cm,
        minimum height=1.7cm,
        align=center,
        font=\small
    },
    audio/.style={
        <->,
        >=Stealth,
        draw=blue!75!black,
        line width=1.1pt
    },
    video/.style={
        <->,
        >=Stealth,
        draw=red!75!black,
        line width=1.1pt
    },
    lab/.style={
        font=\scriptsize,
        fill=white,
        inner sep=2pt
    }
]

% ==========================================
% APPLICAZIONI
% ==========================================

\node[app] (A) at (-5.5,0) {
    \textbf{Applicazione}\\
    \textbf{A}
};

\node[app] (C) at (5.5,0) {
    \textbf{Applicazione}\\
    \textbf{C}
};

\node[app] (B) at (0,-5.5) {
    \textbf{Applicazione}\\
    \textbf{B}
};

% ==========================================
% GRUPPO MULTICAST
% ==========================================

\node[multicast] (M) at (0,0) {
    \textbf{\large MULTICAST}\\[5pt]
    \texttt{224.0.1.140}
};

% ==========================================
% APPLICAZIONE A - MULTICAST
% ==========================================

\draw[audio] (-4.25,0.45) -- (-1.85,0.45);
\draw[audio] (-4.25,0.15) -- (-1.85,0.15);

\draw[video] (-4.25,-0.15) -- (-1.85,-0.15);
\draw[video] (-4.25,-0.45) -- (-1.85,-0.45);

% ==========================================
% APPLICAZIONE C - MULTICAST
% ==========================================

\draw[audio] (1.85,0.45) -- (4.25,0.45);
\draw[audio] (1.85,0.15) -- (4.25,0.15);

\draw[video] (1.85,-0.15) -- (4.25,-0.15);
\draw[video] (1.85,-0.45) -- (4.25,-0.45);

% ==========================================
% APPLICAZIONE B - MULTICAST
% ==========================================

\draw[audio] (-0.55,-1.0) -- (-0.55,-4.25);
\draw[audio] (-0.20,-1.0) -- (-0.20,-4.25);

\draw[video] (0.20,-1.0) -- (0.20,-4.25);
\draw[video] (0.55,-1.0) -- (0.55,-4.25);

% ==========================================
% LEGENDA
% ==========================================

\node[font=\scriptsize] at (0,-7.0) {
    \textcolor{blue!75!black}{\rule{0.5cm}{1.2pt}}
    \quad RTP/RTCP Audio
    \qquad
    \textcolor{red!75!black}{\rule{0.5cm}{1.2pt}}
    \quad RTP/RTCP Video
};

\end{tikzpicture}
\end{figure}

Ogni partecipante invia i dati audio in pacchetti da $20 ms$ di durata con un header RTP in cui è indicata la codifica usata per l'audio. Il payload type può cambiare durante la conferenza per reagire ad esempio ad un calo di banda.

## Protocollo di trasporto (RTP)

Per ogni partecipante di una conferenza, la sessione RTP è definita da una particolare coppia di indirizzi di destinazione:

1. indirizzo di rete
2. una coppia di porte (RTP e RTCP)

In una conferenza multimediale ogni media (audio o video) ha una sua separata sessione con i propri pacchetti RTCP.

Il pacchetto dati consiste in un header fisso RTP, una eventuale lista chiamata contributing source (CSRC) e il payload data (la sorgente dati).

I primi **12 byte** costituiscono l'header fisso, presente in ogni pacchetto RTP, seguito eventualmente dalla lista degli identificatori CSRC (da 0 a 15 elementi da 32 bit ciascuno):

\begin{figure}[H]
\centering
\begin{tikzpicture}[scale=0.38, every node/.style={font=\scriptsize}]
  % Griglia principale 32 bit x 4 righe (12 byte + CSRC)
  \draw[thick] (0,0) rectangle (32,10);
  
  % Linee orizzontali
  \draw[thick] (0,8) -- (32,8);
  \draw[thick] (0,6) -- (32,6);
  \draw[thick] (0,4) -- (32,4);
  \draw[thick, dashed] (0,2) -- (32,2);

  % Riga 1 (Bit 0-31)
  \draw (2,8) -- (2,10);
  \draw (3,8) -- (3,10);
  \draw (4,8) -- (4,10);
  \draw (8,8) -- (8,10);
  \draw (9,8) -- (9,10);
  \draw (16,8) -- (16,10);

  \node at (1,9) {V};
  \node at (2.5,9) {P};
  \node at (3.5,9) {X};
  \node at (6,9) {CC};
  \node at (8.5,9) {M};
  \node at (12.5,9) {PT};
  \node at (24,9) {Sequence Number};

  % Riga 2: Timestamp
  \node at (16,7) {Timestamp};

  % Riga 3: SSRC
  \node at (16,5) {SSRC (Synchronization Source Identifier)};

  % Riga 4: CSRC (opzionale)
  \node at (16,3) {CSRC (Contributing Source Identifiers - opzionale, 0..15)};
  
  % Riga 5: Payload
  \node at (16,1) {\textit{Payload Data (Audio / Video)}};

  % Indicatori bit in alto
  \node[above] at (0.3,10) {\tiny 0};
  \node[above] at (8,10) {\tiny 8};
  \node[above] at (16,10) {\tiny 16};
  \node[above] at (31.7,10) {\tiny 31};
\end{tikzpicture}
\caption{Struttura del pacchetto e dell'header RTP}
\end{figure}

- **V (Version - 2 bit):** indica la versione del protocollo (attualmente la versione 2).
- **P (Padding - 1 bit):** se impostato a 1, indica che il pacchetto contiene byte di riempimento aggiuntivi alla fine.
- **X (Extension - 1 bit):** se impostato a 1, indica la presenza di un'estensione dell'header subito dopo i campi CSRC.
- **CC (CSRC Count - 4 bit):** specifica il numero di identificatori CSRC (da 0 a 15) che seguono l'header fisso.
- **M (Marker - 1 bit):** segnala eventi significativi nel flusso (ad esempio l'inizio di un nuovo fotogramma video o di una frase dopo una pausa audio).
- **PT (Payload Type - 7 bit):** identifica il formato di codifica del contenuto trasportato (es. H.264).
- **Sequence Number (16 bit):** numero progressivo incrementato di 1 per ogni pacchetto inviato; consente al ricevitore di riordinare i pacchetti e rilevare eventuali perdite.
- **Timestamp (32 bit):** indica l'istante di campionamento del primo byte del pacchetto; permette di sincronizzare i flussi.
- **SSRC (32 bit):** identifica in modo univoco la sorgente del flusso all'interno della sessione RTP.
- **CSRC (32 bit ciascuno):** elenca le sorgenti originali che hanno contribuito al pacchetto nel caso in cui il flusso sia stato combinato da un *mixer* RTP.

## Protocollo di controllo (RTCP)

L'RTP Control Protocol è basato sulla trasmissione periodica dei pacchetti di controllo a tutti i partecipanti ad una sessione. Il protocollo sottostante deve quindi provvedere alla separazione dei pacchetti usando porte con numeri diversi.

L'RTCP ha 4 funzioni:

1. controllo qualità della trasmissione dati
2. assegna CNAME (codice univoco assegnato ad ogni mittente in modo da riconoscerlo anche nel caso di un cambio di codice sessione)
3. regolazione del traffico
4. gestione conferenze aperte (opzionale)

RTCP si basa sulla trasmissione di 5 tipi di pacchetto:

- SR (sender report): per portare statistiche di ricezione e trasmissione
- RR (receiver report): statistiche di ricezione
- SDES (source descriptor): per gli elementi di descrizione, incluso CNAME
- BYE: fine di una partecipazione
- APP: pacchetti per funzioni specifiche di un'applicazione

Ogni pacchetto è costituito da una prima parte fissa e da una seconda variabile. Più pacchetti RTCP possono essere inviati in uno stesso pacchetto UDP, ogni pacchetto deve però essere processato indipendentemente.

## Banda impiegata

RTP è un protocollo progettato per sessioni che vanno da pochi a migliaia di partecipanti, quindi non solo per servizi di videoconferenza ma anche per servizi di video on demand, o trasmissioni “TV” su Internet. Non stupisce quindi l’attenzione che viene data al controllo della banda impiegata.

Prima di tutto va notato che la banda impiegata dalle trasmissioni audio sono autolimitate perché in generale parla un solo interlocutore alla volta. Per quanto riguarda il traffico video, esso cresce con il numero dei partecipanti, ma si suppone che in una conferenza il numero dei partecipanti sia limitato mentre in una trasmissione TV, la sorgente video è una sola. Si conclude quindi che anche il traffico video è autolimitato.

\begin{figure}[htbp]
\centering
\begin{tikzpicture}[
    x=1cm,
    y=1cm,
    line width=0.8pt,
    >=stealth,
    font=\small
]

% Dimensioni barra
\def\L{12}
\def\H{1.55}
\def\C{0.75}

% Barra principale
\draw (0,0) rectangle (\L,\H);
\draw (\C,0) -- (\C,\H);

% Testi nella barra
\node[rotate=90,font=\bfseries\small] (node1)
    at (0.37,0.775) {T. RTCP};

\node[font=\bfseries] at (6.4,0.775)
    {Traffico RTP};

% Casella intervallo di trasmissione
\draw (-0.1,3.85) rectangle (4.85,4.65);
\node[font=\bfseries] at (2.375,4.25)
    {Intervallo di trasmissione.};

% Freccia verso RTCP
\draw (0.37,3.85) -- (0.37,1.55);

% Casella tipo codifica
\draw (3.5,2.45) rectangle (8.9,3.25);
\node[font=\bfseries] at (6.2,2.85)
    {Tipo codifica audio/video.};

% Freccia verso RTP
\draw (6.2,2.45) -- (6.2,1.55);

% Percentuali
\node[anchor=west] at (-0.22,-0.38) {0\%};
\node[anchor=west] at (0.46,-0.38) {5\%};
\node[anchor=west] at (11.51,-0.37) {100\%};

% Freccia larghezza di banda
\draw[<->] (0,-1.15) -- (\L,-1.15);

% Etichetta larghezza di banda
\node[fill=white,inner sep=4pt] at (6,-1.15)
    {Larghezza di banda usata.};

\end{tikzpicture}
\end{figure}

Per ogni sessione si suppone quindi che il traffico sia sottoposto ad un limite di banda, da dividere fra i partecipanti. Tale limite di banda può essere scelto secondo qualche criterio (ad esempio il costo della banda, o una percentuale della banda disponibile).

# Vehicular Ad-hoc NETwork (VANET)

Il termine VANET indica una recente tipologia di rete wireless che sfrutta i veicoli come nodi occasionali. La topologia della rete non è statica ma è in continua evoluzione a causa della mobilità dei suoi nodi.
Un veicolo per essere considerato un nodo della rete, deve essere dotato di una OBU (On Board Unit) in grado di comunicare con altre OBU o con infrastrutture statiche. Le antenne fisse, dislocate lungo il reticolo stradale sono dette RSU (Road Side Unit). Oltre a queste, i veicoli sono in grado di sfruttare nel caso altre tecnologie wireless, ad esempio le attuali reti cellulari. Esistono quindi due tipologie di VANET che spesso interagiscono tra loro: V2V e V2I. V2V sta per Vehicle-to-Vehicle e riguarda la comunicazione diretta tra veicoli. V2I sta per Vehicle-to-Infrastructure e riguarda il collegamento tra veicoli e infrastruttura fissa.

Le VANET hanno come obiettivo principale quello di migliorare la sicurezza stradale, ridurre gli incidenti, gli ingorghi e l’inquinamento, rendendo il traffico più efficiente. Le loro applicazioni si dividono in quattro categorie: sicurezza attiva, che avvisa i veicoli di pericoli e incidenti; servizi di pubblica sicurezza, che supportano i soccorsi e i controlli stradali; ausilio alla guida, che aiuta a trovare parcheggi, evitare ingorghi e scegliere percorsi migliori; business ed entertainment, che offre servizi come accesso a Internet, download di file e informazioni su punti di interesse.

Alcuni servizi funzionano grazie alla comunicazione diretta tra veicoli, mentre altri richiedono il collegamento con infrastrutture fisse chiamate RSU. Queste ultime permettono anche di offrire servizi a pagamento, creando opportunità di guadagno per gli operatori. Un ostacolo alla diffusione delle VANET è però il numero ancora limitato di veicoli dotati di OBU.

## Capacità di processing

A differenza dei dispositivi mobili tradizionali, i veicoli nelle VANET non presentano significativi vincoli energetici, di memoria o di capacità di elaborazione, potendo sfruttare le risorse già presenti a bordo del veicolo. Ciò consente di sviluppare algoritmi orientati principalmente alle prestazioni, senza dover privilegiare l'ottimizzazione dei consumi energetici.

## Diversa mobilità

Il movimento dei veicoli è strettamente connesso all'infrastruttura stradale, che può estendersi dalle reti autostradali fino ai contesti urbani. A seconda dello scenario considerato, si possono individuare condizioni differenti in termini di densità veicolare, modalità di spostamento, presenza di ostacoli strutturali e velocità di percorrenza. Quest'ultimo fattore, in particolare, influisce significativamente sulla dinamicità della topologia delle reti VANET. A causa dell'elevata mobilità dei nodi, infatti, un veicolo può entrare a far parte della rete e disconnettersi da essa in un intervallo di tempo molto breve, determinando frequenti e rapidi cambiamenti nella topologia di rete.

## Problematiche

La scarsa diffusione delle VANET rappresenta ancora una delle principali sfide, poiché la qualità dei servizi offerti aumenta con il numero di veicoli dotati di OBU. Per favorirne la diffusione, è importante sviluppare applicazioni di informazione e intrattenimento, capaci di attirare gli utenti e incentivare l'adozione di questa tecnologia, favorendo così anche l'utilizzo di servizi legati alla sicurezza e all'efficienza dei trasporti. Accanto a questo aspetto, emerge la necessità di affrontare questioni tecniche legate alla mobilità dei veicoli e alla dinamicità della topologia di rete. In particolare, i protocolli di routing devono essere in grado di adattarsi ai continui cambiamenti della rete e garantire una distribuzione efficiente delle informazioni in base alle esigenze delle diverse applicazioni.

## Routing

Nelle VANET uno degli aspetti più importanti è il routing, ovvero il processo che permette ai veicoli di scambiarsi informazioni ed individuare il percorso migliore per farlo.

Inizialmente si è cercato di adattare protocolli già utilizzati, come AODV (Ad-hoc On-demand Distance Vector) e DSR (Dynamic Source Routing). Questi protocolli si basano sulle informazioni relative ai collegamenti tra i nodi della rete e vengono quindi definiti *topology-based*. Il loro funzionamento è adatto alle reti veicolari perché sono caratterizzate da auto-organizzazione e capacità di gestire autonomamente le comunicazioni.

Un'altra categoria è rappresentata dai protocolli *position-based*, come GPSR (Greedy Perimeter Stateless Routing) e GPCR (Greedy Perimeter Coordinator Routing). A differenza dei precedenti, questi protocolli non considerano principalmente i collegamenti tra i veicoli, ma utilizzano la loro posizione geografica (GPS) per decidere come instradare i messaggi.

Esistono poi i protocolli *cluster-based*, che hanno l'obiettivo di organizzare la rete attraverso il raggruppamento dei veicoli in gruppi chiamati cluster. All'interno di ogni gruppo può essere presente un veicolo particolare, chiamato Cluster Head, che si occupa di coordinare le comunicazioni sia tra i veicoli dello stesso cluster sia tra cluster differenti.

\begin{figure}[H]
\centering
\begin{tikzpicture}[
  >=Stealth,
  veh/.style={rectangle, rounded corners=4pt, minimum width=0.85cm, minimum height=0.38cm, inner sep=0pt, draw=none},
  head/.style={veh, fill=PrimaryColor},
  norm/.style={veh, fill={rgb,255:red,142;green,174;blue,214}},
  cluster/.style={draw=AccentColor, line width=0.9pt, fill=AccentColor!15, fill opacity=0.45},
  dirarrow/.style={->, line width=1.6pt, draw=PrimaryColor!80}
]
  \colorlet{roadbg}{PrimaryColor!35!LightBg}

  % --- CARREGGIATA SUPERIORE (verso sinistra) ---
  \fill[roadbg] (0, 2.2) rectangle (12.4, 3.55);
  \draw[white, dashed, line width=1.3pt] (0, 2.875) -- (12.4, 2.875);

  % Frecce direzione sinistra (corsie superiore e inferiore)
  \draw[dirarrow] (1.3, 3.22) -- (0.4, 3.22);
  \draw[dirarrow] (1.3, 2.52) -- (0.4, 2.52);
  \draw[dirarrow] (6.3, 3.22) -- (5.4, 3.22);
  \draw[dirarrow] (6.3, 2.52) -- (5.4, 2.52);
  \draw[dirarrow] (12.1, 3.22) -- (11.2, 3.22);
  \draw[dirarrow] (12.1, 2.52) -- (11.2, 2.52);

  % Cluster 1 (superiore)
  \draw[cluster] (1.6, 2.23) rectangle (4.5, 3.52);
  \node[head] at (3.2, 3.22) {};
  \node[norm] at (4.05, 3.22) {};
  \node[norm] at (2.15, 2.52) {};

  % Cluster 2 (superiore)
  \draw[cluster] (4.75, 2.23) rectangle (7.95, 3.52);
  \node[norm] at (6.55, 3.22) {};
  \node[norm] at (7.55, 3.22) {};
  \node[norm] at (5.25, 2.52) {};
  \node[head] at (7.25, 2.52) {};

  % Cluster 3 (superiore)
  \draw[cluster] (8.2, 2.23) rectangle (10.95, 3.52);
  \node[head] at (9.85, 3.22) {};
  \node[norm] at (8.65, 2.52) {};
  \node[norm] at (10.45, 2.52) {};

  % --- CARREGGIATA INFERIORE (verso destra) ---
  \fill[roadbg] (0, 0.55) rectangle (12.4, 1.9);
  \draw[white, dashed, line width=1.3pt] (0, 1.225) -- (12.4, 1.225);

  % Frecce direzione destra (corsie superiore e inferiore)
  \draw[dirarrow] (0.5, 1.57) -- (1.4, 1.57);
  \draw[dirarrow] (0.5, 0.87) -- (1.4, 0.87);
  \draw[dirarrow] (5.5, 1.57) -- (6.4, 1.57);
  \draw[dirarrow] (5.5, 0.87) -- (6.4, 0.87);
  \draw[dirarrow] (11.2, 1.57) -- (12.1, 1.57);
  \draw[dirarrow] (11.2, 0.87) -- (12.1, 0.87);

  % Cluster 1 (inferiore)
  \draw[cluster] (1.6, 0.58) rectangle (6.45, 1.87);
  \node[norm] at (2.8, 1.57) {};
  \node[norm] at (4.45, 1.57) {};
  \node[norm] at (5.35, 1.57) {};
  \node[norm] at (2.15, 0.87) {};
  \node[head] at (4.05, 0.87) {};

  % Cluster 2 (inferiore)
  \draw[cluster] (6.7, 0.58) rectangle (10.95, 1.87);
  \node[norm] at (7.85, 1.57) {};
  \node[norm] at (10.35, 1.57) {};
  \node[norm] at (7.15, 0.87) {};
  \node[head] at (8.85, 0.87) {};
  \node[norm] at (10.05, 0.87) {};

  % --- LEGENDA ---
  \draw[draw=BorderGray, line width=0.8pt, fill=LightBg, rounded corners=2pt] (0, -0.55) rectangle (12.4, 0.15);
  \draw[cluster] (0.3, -0.42) rectangle (1.45, 0.02);
  \node[right, font=\sffamily\small, text=PrimaryColor] at (1.55, -0.2) {Cluster};

  \node[head] at (3.55, -0.2) {};
  \node[right, font=\sffamily\small, text=PrimaryColor] at (4.1, -0.2) {Cluster head vehicle};

  \node[norm] at (8.45, -0.2) {};
  \node[right, font=\sffamily\small, text=PrimaryColor] at (9.0, -0.2) {Normal vehicle};
\end{tikzpicture}
\caption{Organizzazione dei veicoli in cluster lungo una strada a doppio senso di marcia}
\end{figure}

Infine, si trovano i protocolli *geocast-based*, che consentono di inviare messaggi a tutti i veicoli presenti in una determinata area geografica, definita ZOR (Zone Of Relevance). Questa modalità è particolarmente utile quando si devono trasmettere segnalazioni relative a incidenti, ostacoli o situazioni di emergenza, raggiungendo solamente i veicoli che si trovano nella zona interessata.

\begin{figure}[htbp]
\centering
\begin{tikzpicture}[
  >=Stealth,
  veh/.style={rectangle, rounded corners=4pt, minimum width=0.72cm, minimum height=0.30cm, inner sep=0pt, draw=none},
  src/.style={veh, fill={rgb,255:red,214;green,82;blue,156}},
  dst/.style={veh, fill=PrimaryColor},
  nrm/.style={veh, fill={rgb,255:red,142;green,174;blue,214}},
  dirarrow/.style={->, line width=1.4pt, draw=black!75},
  lblarrow/.style={->, line width=1.2pt, draw=black!85}
]
  \colorlet{roadbg}{PrimaryColor!35!LightBg}

  % =========================================================
  % (a) UNICAST ROUTING (y base = 9.2)
  % =========================================================
  \begin{scope}[yshift=9.2cm]
    \fill[roadbg] (0, 1.25) rectangle (12.0, 2.25);
    \draw[white, dashed, line width=1.1pt] (0, 1.75) -- (12.0, 1.75);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x+0.8, 2.0) -- (\x, 2.0);
      \draw[dirarrow] (\x+0.8, 1.5) -- (\x, 1.5);
    }
    \fill[roadbg] (0, 0) rectangle (12.0, 1.0);
    \draw[white, dashed, line width=1.1pt] (0, 0.5) -- (12.0, 0.5);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x, 0.75) -- (\x+0.8, 0.75);
      \draw[dirarrow] (\x, 0.25) -- (\x+0.8, 0.25);
    }

    \node[nrm] at (2.3, 2.0) {};
    \node[nrm] at (3.9, 2.0) {};
    \node[nrm] at (4.9, 2.0) {};
    \node[nrm] at (7.8, 2.0) {};
    \node[dst] at (9.8, 2.0) {};

    \node[nrm] at (1.9, 1.5) {};
    \node[nrm] at (4.9, 1.5) {};
    \node[nrm] at (7.0, 1.5) {};
    \node[nrm] at (8.8, 1.5) {};
    \node[nrm] at (10.3, 1.5) {};

    \node[nrm] at (3.1, 0.75) {};
    \node[nrm] at (4.2, 0.75) {};
    \node[nrm] at (5.1, 0.75) {};
    \node[nrm] at (8.0, 0.75) {};
    \node[nrm] at (10.1, 0.75) {};

    \node[nrm] at (2.1, 0.25) {};
    \node[nrm] at (4.1, 0.25) {};
    \node[nrm] at (5.0, 0.25) {};
    \node[src] at (7.0, 0.25) {};
    \node[nrm] at (8.5, 0.25) {};
    \node[nrm] at (9.8, 0.25) {};

    \node[below, font=\sffamily\small] at (6.0, -0.1) {(a) Unicast routing};
  \end{scope}

  % =========================================================
  % (b) BROADCAST ROUTING (y base = 5.2)
  % =========================================================
  \begin{scope}[yshift=5.2cm]
    \fill[roadbg] (0, 1.25) rectangle (12.0, 2.25);
    \draw[white, dashed, line width=1.1pt] (0, 1.75) -- (12.0, 1.75);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x+0.8, 2.0) -- (\x, 2.0);
      \draw[dirarrow] (\x+0.8, 1.5) -- (\x, 1.5);
    }
    \fill[roadbg] (0, 0) rectangle (12.0, 1.0);
    \draw[white, dashed, line width=1.1pt] (0, 0.5) -- (12.0, 0.5);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x, 0.75) -- (\x+0.8, 0.75);
      \draw[dirarrow] (\x, 0.25) -- (\x+0.8, 0.25);
    }

    \node[dst] at (2.3, 2.0) {};
    \node[dst] at (3.9, 2.0) {};
    \node[dst] at (4.9, 2.0) {};
    \node[dst] at (7.8, 2.0) {};
    \node[dst] at (9.8, 2.0) {};

    \node[dst] at (1.9, 1.5) {};
    \node[dst] at (4.9, 1.5) {};
    \node[dst] at (7.0, 1.5) {};
    \node[dst] at (8.8, 1.5) {};
    \node[dst] at (10.3, 1.5) {};

    \node[dst] at (3.1, 0.75) {};
    \node[dst] at (4.2, 0.75) {};
    \node[dst] at (5.1, 0.75) {};
    \node[dst] at (8.0, 0.75) {};
    \node[dst] at (10.1, 0.75) {};

    \node[dst] at (2.1, 0.25) {};
    \node[dst] at (4.1, 0.25) {};
    \node[dst] at (5.0, 0.25) {};
    \node[src] at (7.0, 0.25) {};
    \node[dst] at (8.5, 0.25) {};
    \node[dst] at (9.8, 0.25) {};

    \node[below, font=\sffamily\small] at (6.0, -0.1) {(b) Broadcast routing};
  \end{scope}

  % =========================================================
  % (c) GEOCAST ROUTING (y base = 1.2)
  % =========================================================
  \begin{scope}[yshift=1.2cm]
    \fill[roadbg] (0, 1.25) rectangle (12.0, 2.25);
    \draw[white, dashed, line width=1.1pt] (0, 1.75) -- (12.0, 1.75);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x+0.8, 2.0) -- (\x, 2.0);
      \draw[dirarrow] (\x+0.8, 1.5) -- (\x, 1.5);
    }
    \fill[roadbg] (0, 0) rectangle (12.0, 1.0);
    \draw[white, dashed, line width=1.1pt] (0, 0.5) -- (12.0, 0.5);
    \foreach \x in {0.4, 5.4, 11.1} {
      \draw[dirarrow] (\x, 0.75) -- (\x+0.8, 0.75);
      \draw[dirarrow] (\x, 0.25) -- (\x+0.8, 0.25);
    }

    \node[nrm] at (2.3, 2.0) {};
    \node[nrm] at (3.9, 2.0) {};
    \node[nrm] at (4.9, 2.0) {};
    \node[nrm] at (7.8, 2.0) {};
    \node[nrm] at (9.8, 2.0) {};

    \node[nrm] at (1.9, 1.5) {};
    \node[nrm] at (4.9, 1.5) {};
    \node[nrm] at (7.0, 1.5) {};
    \node[nrm] at (8.8, 1.5) {};
    \node[nrm] at (10.3, 1.5) {};

    \node[dst] at (3.1, 0.75) {};
    \node[dst] at (4.2, 0.75) {};
    \node[dst] at (5.1, 0.75) {};
    \node[nrm] at (8.0, 0.75) {};
    \node[nrm] at (10.1, 0.75) {};

    \node[dst] at (2.1, 0.25) {};
    \node[dst] at (4.1, 0.25) {};
    \node[dst] at (5.0, 0.25) {};
    \node[src] at (7.0, 0.25) {};
    \node[nrm] at (8.5, 0.25) {};
    \node[nrm] at (9.8, 0.25) {};

    \draw[draw=black!85, line width=0.8pt, fill=black!50, fill opacity=0.35, rounded corners=8pt]
      (1.55, 0.05) -- (1.55, 0.96) -- (6.6, 0.96) -- (7.55, 0.55) -- (7.55, 0.05) -- cycle;

    \draw[lblarrow] (3.6, -0.42) -- (4.3, -0.02);
    \node[below, font=\sffamily\small] at (3.3, -0.42) {Alert area (ZOR)};

    \draw[lblarrow, draw={rgb,255:red,214;green,82;blue,156}] (7.65, -0.42) -- (7.15, 0.04);
    \node[below, font=\sffamily\small, text={rgb,255:red,214;green,82;blue,156}] at (7.95, -0.42) {Accident};

    \node[below, font=\sffamily\small] at (6.0, -0.95) {(c) Geocast routing};
  \end{scope}

  % =========================================================
  % LEGENDA
  % =========================================================
  \begin{scope}[yshift=-16pt]
    \draw[draw=BorderGray, line width=0.8pt, fill=LightBg] (0.3, -0.65) rectangle (11.7, 0.05);
    \node[src] at (1.1, -0.3) {};
    \node[right, font=\sffamily\small] at (1.55, -0.3) {Source vehicle};
    \node[dst] at (4.7, -0.3) {};
    \node[right, font=\sffamily\small] at (5.15, -0.3) {Destination vehicle};
    \node[nrm] at (8.7, -0.3) {};
    \node[right, font=\sffamily\small] at (9.15, -0.3) {Normal vehicle};
  \end{scope}
\end{tikzpicture}
\caption{Confronto tra modalità di routing veicolare: unicast, broadcast e geocast}
\end{figure}

## Protocollo IEEE 802.11p

Nelle reti veicolari, uno dei problemi principali riguarda la gestione dell'accesso al canale di comunicazione, cioè il modo in cui i veicoli possono trasmettere e ricevere informazioni. Nelle comunicazioni V2V (Vehicle-to-Vehicle), infatti, non esiste un dispositivo centrale che coordina le trasmissioni: ogni veicolo comunica direttamente con gli altri attraverso segnali radio. Inoltre, poiché i veicoli sono in continuo movimento, la composizione della rete cambia frequentemente e più veicoli possono tentare di trasmettere contemporaneamente, causando possibili interferenze e collisioni tra i messaggi.

Per gestire queste comunicazioni viene utilizzato un protocollo MAC (Medium Access Control), che stabilisce le regole con cui i dispositivi accedono al canale radio condiviso. Il suo compito è garantire che i messaggi vengano trasmessi e ricevuti correttamente, riducendo i tempi di attesa e limitando la congestione della rete. Deve inoltre garantire una buona resistenza al fading, ovvero le variazioni di intensità del segnale radio causate, ad esempio, dalla presenza di ostacoli o dalla riflessione delle onde radio sugli edifici e sugli altri veicoli.

\begin{figure}[H]
\centering
\begin{tikzpicture}[
    car/.style={draw, rounded corners=3pt,
        minimum width=1.5cm, minimum height=0.65cm,
        fill=blue!12, thick},
    signal/.style={-{Stealth}, thick, blue!70},
    node distance=2.5cm
]

% Veicoli
\node[car] (A) at (0,0) {Veicolo 1};
\node[car] (B) at (5,0) {Veicolo 2};
\node[car] (C) at (10,0) {Veicolo 3};

% Comunicazioni
\draw[signal] (A.east) -- node[above]
{Messaggio V2V} (B.west);

\draw[signal] (B.east) -- node[above]
{Messaggio V2V} (C.west);

% Canale condiviso
\draw[thick, dashed, red!70]
(-0.8,-1.2) -- (10.8,-1.2);

\node[below] at (5,-0.75)
{Canale radio condiviso};

% MAC
\node[draw, rounded corners, fill=orange!15,
    minimum width=3cm, minimum height=0.7cm]
    at (5,-2.2) {Protocollo MAC};

\draw[-{Stealth}, thick] (5,-1.2) -- (5,-1.85);

\node[align=center, font=\small] at (5,-3.1)
{Gestione degli accessi\\
Riduzione delle collisioni e della congestione};

\end{tikzpicture}
\caption{Comunicazione V2V e gestione del canale
tramite protocollo MAC.}
\label{fig:mac_v2v}
\end{figure}

Il protocollo utilizzato come riferimento per queste comunicazioni è IEEE 802.11p, una versione dello standard Wi-Fi IEEE 802.11 adattata alle particolari condizioni delle reti veicolari. Il suo obiettivo è consentire lo scambio di informazioni tra veicoli in modo rapido, anche quando questi si spostano ad alta velocità.

Lo standard IEEE 802.11p interviene su due livelli: il livello fisico (PHY) e il livello MAC. Il livello fisico si occupa della trasmissione dei segnali radio, mentre il livello MAC gestisce l'accesso dei dispositivi al canale di comunicazione.

Per quanto riguarda il livello fisico, IEEE 802.11p utilizza la banda di frequenza a 5,9 GHz e la tecnica di modulazione OFDM (Orthogonal Frequency Division Multiplexing). Questa tecnica suddivide la trasmissione dei dati su più sottoportanti, permettendo di gestire meglio gli effetti delle interferenze e delle variazioni del segnale. La larghezza di banda del canale è di 10 MHz, la metà rispetto ai 20 MHz utilizzati dallo standard IEEE 802.11a. Questa scelta consente di aumentare la durata dei simboli trasmessi e migliorare la resistenza alla propagazione multipath, un fenomeno per cui lo stesso segnale raggiunge il ricevitore attraverso percorsi differenti, ad esempio a causa delle riflessioni sugli edifici o sugli altri veicoli.

Per quanto riguarda il livello MAC, la principale esigenza è ridurre il tempo necessario per avviare una comunicazione. A differenza delle normali reti Wi-Fi, IEEE 802.11p non richiede le tradizionali procedure di autenticazione e associazione prima dello scambio dei dati. Questo permette ai veicoli di iniziare a comunicare rapidamente, senza dover effettuare passaggi preliminari che potrebbero causare ritardi. Tale caratteristica è particolarmente importante nelle applicazioni di sicurezza, in cui un messaggio relativo a un incidente o a un pericolo deve essere trasmesso nel minor tempo possibile.

Per rendere possibile questo tipo di comunicazione, IEEE 802.11p introduce la modalità WAVE (Wireless Access in Vehicular Environments), progettata specificamente per gli ambienti veicolari. Questa modalità permette ai dispositivi di scambiarsi dati senza dover completare le procedure di connessione tipiche delle reti Wi-Fi tradizionali.

All'interno di WAVE viene definita la WBSS (WAVE Basic Service Set), ovvero un insieme di stazioni, rappresentate dai veicoli, che comunicano utilizzando un identificativo comune chiamato BSSID (Basic Service Set Identifier). Il BSSID serve quindi a identificare il gruppo di comunicazione a cui appartengono le stazioni.

La creazione di una WBSS avviene attraverso l'invio di un messaggio chiamato WAVE Beacon. Questo messaggio contiene le informazioni necessarie affinché gli altri veicoli possano configurarsi per comunicare utilizzando il BSSID della WBSS. Un veicolo entra a far parte del gruppo quando inizia a inviare e ricevere pacchetti con quell'identificativo, mentre ne esce quando interrompe tale attività. Ogni veicolo può appartenere a una sola WBSS alla volta.

\begin{figure}[H]
\centering
\begin{tikzpicture}[
    vehicle/.style={
        draw, rounded corners=3pt,
        minimum width=1.5cm,
        minimum height=0.7cm,
        thick, align=center
    },
    beacon/.style={-{Stealth}, thick, blue},
    wildcard/.style={-{Stealth}, thick, red, dashed}
]

% WBSS
\node[
    draw=blue!70,
    dashed,
    rounded corners=8pt,
    minimum width=7cm,
    minimum height=3cm,
    fill=blue!5
] at (0,0) {};

\node[blue!70!black, font=\bfseries]
at (0,1.65) {WBSS};

% Veicoli interni
\node[vehicle, fill=blue!20] (A) at (-2,0.5)
{Veicolo A};

\node[vehicle, fill=blue!20] (B) at (2,0.5)
{Veicolo B};

\node[vehicle, fill=blue!20] (C) at (0,-0.8)
{Veicolo C};

% Comunicazioni interne
\draw[beacon] (A.east) -- node[above,font=\scriptsize]
{BSSID} (B.west);

\draw[beacon] (A.south east) -- (C.north west);

% Veicolo esterno
\node[vehicle, fill=gray!20] (D) at (5,0)
{Veicolo D};

\node[below, font=\small] at (0,-1.8)
{Veicoli appartenenti alla stessa WBSS};

% Comunicazione esterna
\draw[wildcard] (B.east) -- node[above, font=\scriptsize,
    align=center] {Wildcard\\BSSID} (D.west);

\node[red!70!black, font=\small, align=center]
at (5,-1.1) {Ricezione del messaggio\\di sicurezza};

\end{tikzpicture}
\caption{Comunicazione all'interno di una WBSS e
trasmissione tramite Wildcard BSSID.}
\label{fig:wave_wbss}
\end{figure}

Un'altra caratteristica importante riguarda il Wildcard BSSID, un identificativo speciale che permette di trasmettere messaggi anche al di fuori della propria WBSS. Normalmente, infatti, un veicolo riceve solamente i pacchetti associati alla WBSS di cui fa parte. Utilizzando il Wildcard BSSID, invece, può inviare messaggi di sicurezza che possono essere ricevuti anche dai veicoli appartenenti ad altri gruppi o che non fanno parte di alcuna WBSS. In questo modo, una segnalazione di incidente o di pericolo può raggiungere tutti i veicoli nelle vicinanze, senza richiedere che appartengano allo stesso gruppo di comunicazione.

In conclusione, IEEE 802.11p permette di adattare le comunicazioni Wi-Fi alle esigenze delle reti veicolari, riducendo i tempi di accesso al canale e consentendo lo scambio rapido di informazioni tra veicoli. La modalità WAVE e l'utilizzo del Wildcard BSSID rendono inoltre possibile la diffusione di messaggi di sicurezza anche al di fuori dei singoli gruppi di comunicazione, contribuendo a migliorare l'efficienza e l'affidabilità delle comunicazioni V2V.

## Cache e distribuzione dei contenuti

La cache è una memoria temporanea, più piccola ma più veloce e meno onerosa rispetto alla memoria principale, trasparente al software e utilizzata per servire rapidamente i dati già richiesti, riducendo il carico sulla sorgente e sulla rete. Quando la memoria principale viene aggiornata senza passare dalla cache, nascono problemi di coerenza, gestiti tramite validazione con la sorgente (es. proxy HTTP) o scadenza a tempo (es. DNS), oltre a politiche di rimpiazzamento, indicizzazione per indirizzo o nome e, in alcuni casi, gestione delle scritture (come nella cache tra CPU e RAM).

Nelle reti veicolari tradizionali, l’assenza di cache negli Access Point e l’elevata mobilità dei veicoli rendono problematico il recupero dei file da origini remote: le connessioni WiFi sono brevi (pochi secondi in ambito urbano), intermittenti (con pause di minuti) e soggette a un alto tasso di perdita (spesso intorno al 20%), mentre i server d’origine presuppongono connessioni end-to-end stabili. Per superare questi limiti, l’infrastruttura CDCI (Content Distribution Community Infrastructure) affianca a ciascun Access Point un File Server locale con cache interna, rinunciando a gerarchie classiche (come il Web caching tradizionale) incompatibili con la breve durata dei contatti.

Sfruttando interessi condivisi all’interno di una comunità veicolare (es. info sul traffico o video locali), la CDCI riduce banda, latenza e traffico verso Internet. Un Content Manager (CM) centralizzato raccoglie statistiche di accesso, popolarità, dimensioni dei file e modelli di mobilità per calcolare periodicamente un’allocazione ottimale entro i vincoli di spazio e tempo di contatto, usando codici a cancellazione (erasure codes) per distribuire blocchi codificati e massimizzare la probabilità di completare il download a ogni passaggio sotto un Access Point. Pur escludendo la comunicazione diretta V2V per motivi pratici, di sicurezza, privacy e assenza di incentivi collaborativi tra nodi, questo approccio semplifica la gestione ma limita le prestazioni rispetto allo scambio cooperativo di frammenti tra veicoli.

---

# References
<!-- Token Ring -->
- <https://en.wikipedia.org/wiki/Token_Ring>
- <https://www3.diism.unisi.it/~giambene/reti_di_telecomunicazioni_materiale/materiale_didattico/Nuovo_Ordinamento/Accesso_multiplo_MAC.PDF>
<!-- Real Time Protocol (RTP) -->
- <https://homes.di.unimi.it/~alberti/Mm07/doc/rtp.pdf>
<!-- VANET -->
- <https://www.leitungssatz-hub.de/it/tecnologie/reti-tsn-automobilistiche>
- <https://www.politesi.polimi.it/bitstream/10589/49521/1/2012_04_Saviori.pdf>
