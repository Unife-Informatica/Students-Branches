import java.io.*;
import java.net.*;

public class Client {
    public static void main(String[] args) {
        if (args.length != 2) {
            System.err.println("Uso: java Client <hostname> <porta>");
            System.exit(1);
        }

        try {
            var socket = new Socket(args[0], Integer.parseInt(args[1]));
            var userIn = new BufferedReader(new InputStreamReader(System.in));
            var networkIn = new BufferedReader(new InputStreamReader(socket.getInputStream(), "UTF-8"));
            var networkOut = new BufferedWriter(new OutputStreamWriter(socket.getOutputStream(), "UTF-8"));

            for (;;) {
                System.out.print("Inserisci nome file ('.' per uscire): ");
                String filename = userIn.readLine();
                if (filename == null || filename.equals(".")) {
                    break;
                }

                System.out.print("Inserisci stringa da cercare: ");
                String pattern = userIn.readLine();
                if (pattern == null) {
                    break;
                }

                /* Invio delle due righe con terminatore '\n' esplicito */
                networkOut.write(filename + "\n");
                networkOut.write(pattern + "\n");
                networkOut.flush();

                /* Lettura risposta fino alla sentinella */
                for (;;) {
                    String line = networkIn.readLine();
                    if (line == null) {
                        System.err.println("Errore: il server ha chiuso la connessione!");
                        socket.close();
                        System.exit(2);
                    }
                    if (line.equals("--- END REQUEST ---")) {
                        break;
                    }
                    System.out.println(line);
                }
            }

            socket.close();
        } catch (IOException e) {
            System.err.println("Errore di I/O: " + e.getMessage());
            System.exit(2);
        }
    }
}