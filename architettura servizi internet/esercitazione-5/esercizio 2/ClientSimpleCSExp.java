
import java.io.*;
import java.net.*;
import java.nio.charset.StandardCharsets;
import java.util.Vector;

public class ClientSimpleCSExp {

    // dimensione massima accettata per una stringa del messaggio, per non
    // allocare buffer enormi se il Server invia una lunghezza sbagliata
    static final int MAX_STRING_SIZE = 16 * 1024 * 1024;

    public static void main(String[] argv) {

        if (argv.length != 2) {
            System.err.println("Uso corretto: java ClientSimpleCSExp server porta");
            System.exit(1);
        }

        try {
            BufferedReader fromUser = new BufferedReader(new InputStreamReader(System.in));

            Socket s = new Socket(argv[0], Integer.parseInt(argv[1]));

            // il protocollo è basato su lunghezze espresse in byte, quindi
            // lavoro con stream di byte e non di caratteri; uso
            // DataInputStream per avere a disposizione readFully
            DataInputStream fromServer = new DataInputStream(new BufferedInputStream(s.getInputStream()));
            OutputStream toServer = s.getOutputStream();

            while (true) {
                System.out.println("Inserisci la tua email ('fine' per uscire):");
                String email = fromUser.readLine();

                if (email == null || email.equals("fine")) {
                    System.out.println("Hai scelto di terminare il programma.");
                    break;
                }

                System.out.println("Inserisci la tua password:");
                String password = fromUser.readLine();

                System.out.println("Inserisci la rivista:");
                String rivista = fromUser.readLine();

                // Calcolo i byte UTF-8 di ciascun campo (la lunghezza in csexp è in byte, non in char)
                byte[] emailUtf8 = email.getBytes(StandardCharsets.UTF_8);
                byte[] passwordUtf8 = password.getBytes(StandardCharsets.UTF_8);
                byte[] rivistaUtf8 = rivista.getBytes(StandardCharsets.UTF_8);

                // Invio la lista di 3 stringhe: (len1:emailLen2:passwordLen3:rivista)
                toServer.write('(');
                toServer.write((emailUtf8.length + ":").getBytes(StandardCharsets.US_ASCII));
                toServer.write(emailUtf8);
                toServer.write((passwordUtf8.length + ":").getBytes(StandardCharsets.US_ASCII));
                toServer.write(passwordUtf8);
                toServer.write((rivistaUtf8.length + ":").getBytes(StandardCharsets.US_ASCII));
                toServer.write(rivistaUtf8);
                toServer.write(')');
                toServer.flush();

                // Leggo la risposta del server (un solo messaggio) e la
                // stampo a video
                Vector<String> resp = readMessage(fromServer);
                if (resp == null) {
                    System.err.println("Il Server ha chiuso la connessione");
                    break;
                }
                for (var m : resp) {
                    System.out.print(m);
                }
            }

            s.close();

        } catch (Exception e) {
            System.err.println(e.getMessage());
            e.printStackTrace();
            System.exit(2);
        }
    }

    // Legge un messaggio nel formato (5:hello3:abc) e restituisce le stringhe
    // che contiene, oppure null se il Server ha chiuso la connessione prima
    // dell'inizio del messaggio
    static Vector<String> readMessage(DataInputStream in) throws IOException {
        Vector<String> res = new Vector<String>();

        int c = in.read();
        if (c == -1) { // connection closed
            return null;
        }
        if (c != '(') {
            throw new IOException("Wrong message format!");
        }

        while ((c = readByte(in)) != ')') {
            // leggo la lunghezza della stringa, cifra per cifra, fino a ':'
            if (c < '1' || c > '9') { // la prima cifra non può essere 0
                throw new IOException("Wrong message format!");
            }
            int size = c - '0';
            while ((c = readByte(in)) != ':') {
                if (c < '0' || c > '9') {
                    throw new IOException("Wrong message format!");
                }
                size = size * 10 + (c - '0');
                if (size > MAX_STRING_SIZE) {
                    throw new IOException("String too long!");
                }
            }

            // read potrebbe leggere meno byte di quelli richiesti:
            // readFully legge esattamente size byte, o solleva
            // EOFException se il Server chiude la connessione
            byte[] buf = new byte[size];
            in.readFully(buf);
            res.addElement(new String(buf, StandardCharsets.UTF_8));
        }

        return res;
    }

    // Legge un byte, sollevando EOFException se il Server ha chiuso la
    // connessione a metà messaggio
    static int readByte(DataInputStream in) throws IOException {
        int c = in.read();
        if (c == -1) {
            throw new EOFException("Connection closed in the middle of a message");
        }
        return c;
    }
}
