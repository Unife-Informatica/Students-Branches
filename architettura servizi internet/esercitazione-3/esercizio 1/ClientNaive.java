import java.io.*;
import java.net.*;

public class ClientNaive
{
    public static void main(String args[])
    {
        if (args.length != 2) {
            System.err.println("Uso: java ClientNaive <hostname> <porta>");
            System.exit(1);
        }

        try {
            String theLine;
            var theSocket = new Socket(args[0], Integer.parseInt(args[1]));

            var userIn = new BufferedReader(new InputStreamReader(System.in));
            System.out.print("Inserisci opzione per ps (invio per nessuna opzione): ");
            var option = userIn.readLine();
            if (option == null) {
                theSocket.close();
                return;
            }
            var networkIn = new BufferedReader(new InputStreamReader(theSocket.getInputStream(),"UTF-8"));
            var networkOut = new BufferedWriter(new OutputStreamWriter(theSocket.getOutputStream(),"UTF-8"));

            if (!option.isEmpty()) {
                networkOut.write(option);
                networkOut.flush();
            }

            theSocket.shutdownOutput();

            // Leggo la risposta finale del server e la stampo a video
            while ((theLine = networkIn.readLine()) != null) {
                System.out.println(theLine);
            }

            // Ricordarsi sempre di chiudere la socket!
            theSocket.close();
        }
        catch (IOException e) {
            System.err.println(e.getMessage());
            e.printStackTrace();
            System.exit(2);
        }
    }
}
