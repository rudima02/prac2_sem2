import java.math.BigInteger;
import java.util.List;
import java.util.Scanner;
import java.io.File;

public class Utils {

    static Scanner sc = new Scanner(System.in);

    public static BigInteger readBig() {
        String s = sc.next();
        return new BigInteger(s);
    }

    public static void printBig(BigInteger value) {
        System.out.print(value.toString());
    }

    public static String readExistingFilename(String prompt) {
        while (true) {
            System.out.print(prompt);
            String filename = sc.nextLine();
            File f = new File(filename);
            if (f.exists()) return filename;
            System.out.println("Файл \"" + filename + "\" не найден. Попробуйте снова.");
        }
    }

    public static int readMode(String prompt) {
        while (true) {
            System.out.print(prompt);
            try {
                int mode = sc.nextInt();
                if (mode == 1 || mode == 2) {
                    sc.nextLine();
                    return mode;
                }
            } catch (Exception e) { sc.nextLine(); }
            System.out.println("Ошибка ввода. Введите 1 или 2.");
        }
    }

    public static void printCF(List<BigInteger> cf) {
        System.out.print("[");
        for (int i = 0; i < cf.size(); i++) {
            printBig(cf.get(i));
            if (i + 1 < cf.size()) System.out.print(", ");
        }
        System.out.println("]");
    }
}
