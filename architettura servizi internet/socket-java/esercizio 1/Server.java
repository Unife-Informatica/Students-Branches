
import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileReader;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.net.ServerSocket;


public class Server {
      public static void main(String[] args) {
        if (args.length != 1) {
            System.out.println("Usage: java <port>");
            System.exit(1);
        }
        // creo socket server e accetto connessione
        try (ServerSocket serverSocket = new ServerSocket(Integer.parseInt(args[0]))) {
            // accetto connessione
            var socket = serverSocket.accept();

            // effettuo io wrapping della socket attiva
            var netIn = new BufferedReader(new InputStreamReader(socket.getInputStream(), "UTF-8"));
            var netOut = new BufferedWriter(new OutputStreamWriter(socket.getOutputStream(), "UTF-8"));

            var filename = netIn.readLine();

            var file = new File(filename);
            if (file.isFile()) {
                try (var fileIn = new BufferedReader(new FileReader(file))) {
                    for (int i = 0; i < 5; i++) {
                        var line = fileIn.readLine();
                        // esco dal ciclo in caso di EOF
                        if (line == null) {
                            break;
                        }
                        netOut.write(line + "\n");
                    }
                }
            }
        } catch (Exception e) {
            System.err.println("Error: " + e.getMessage());
            e.printStackTrace(System.err);
            System.exit(2);
        }
    }
}
