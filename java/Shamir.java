import java.math.BigInteger;
import java.util.*;
import java.io.*;
import java.nio.file.Files;
import java.io.IOException;

public class Shamir {

    public static void saveToBinary(String filename, List<BigInteger> values, BigInteger p) throws IOException {

        try (FileOutputStream out = new FileOutputStream(filename)) {

            int bytes = 1;
            BigInteger limit = BigInteger.valueOf(0xFF);
            if (p.compareTo(BigInteger.valueOf(0xFF)) > 0) bytes = 2;
            if (p.compareTo(BigInteger.valueOf(0xFFFF)) > 0) bytes = 4;
            if (p.compareTo(BigInteger.valueOf(0xFFFFFFFFL)) > 0) bytes = 8;

            for (BigInteger v : values) {
                byte[] b = new byte[bytes];
                BigInteger temp = v;
                for (int i = bytes - 1; i >= 0; i--) {
                    b[i] = temp.and(BigInteger.valueOf(0xFF)).byteValue();
                    temp = temp.shiftRight(8);
                }
                out.write(b);
            }
        }
    }

    public static void shamir(String inputFile, BigInteger a, BigInteger b, BigInteger p) throws Exception {

        if (!p.isProbablePrime(10))
            throw new RuntimeException("p должно быть простым");

        if (!MathUtils.gcd(a, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE) ||
            !MathUtils.gcd(b, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE))
            throw new RuntimeException("a и b должны быть взаимно простыми с p-1");

        BigInteger aInv = MathUtils.modInverse(a, p.subtract(BigInteger.ONE));
        BigInteger bInv = MathUtils.modInverse(b, p.subtract(BigInteger.ONE));

        byte[] bytes = Files.readAllBytes(new File(inputFile).toPath());

        List<BigInteger> X1_list = new ArrayList<>();
        List<BigInteger> X2_list = new ArrayList<>();
        List<BigInteger> X3_list = new ArrayList<>();
        List<Byte> decryptedBytes = new ArrayList<>();

        for (byte c : bytes) {
            BigInteger m = BigInteger.valueOf(c & 0xFF);
            if (m.compareTo(p) >= 0)
                throw new RuntimeException("Символ >= p, увеличьте p");

            BigInteger X1 = MathUtils.powMod(m, a, p);
            BigInteger X2 = MathUtils.powMod(X1, b, p);
            BigInteger X3 = MathUtils.powMod(X2, aInv, p);
            BigInteger X4 = MathUtils.powMod(X3, bInv, p);

            X1_list.add(X1);
            X2_list.add(X2);
            X3_list.add(X3);
            decryptedBytes.add(X4.byteValue());
        }

        saveToBinary("X1.bin", X1_list, p);
        saveToBinary("X2.bin", X2_list, p);
        saveToBinary("X3.bin", X3_list, p);

        try (FileOutputStream out = new FileOutputStream("decrypted.txt")) {
            for (Byte bByte : decryptedBytes) {
                out.write(bByte);
            }
        }

        System.out.println("Готово! Файлы X1.bin, X2.bin, X3.bin сохранены, decrypted.txt создан.");
    }

    public static void shamirMITM(String inputFile, BigInteger a, BigInteger b, BigInteger p) throws Exception {

        try (FileInputStream in = new FileInputStream(inputFile);
             FileOutputStream malloryOut = new FileOutputStream("mallory_decrypted.txt");
             FileOutputStream bobOut = new FileOutputStream("decrypted_to_bob.txt")) {

            int c;
            while ((c = in.read()) != -1) {
                BigInteger m = BigInteger.valueOf(c & 0xFF);

                BigInteger c1 = MathUtils.powMod(m, a, p);

                BigInteger mallory = MathUtils.powMod(c1, MathUtils.modInverse(a, p.subtract(BigInteger.ONE)), p);
                malloryOut.write(mallory.byteValue());

                BigInteger fake = BigInteger.valueOf(42);
                BigInteger bob = MathUtils.powMod(fake, MathUtils.modInverse(b, p.subtract(BigInteger.ONE)), p);
                bobOut.write(bob.byteValue());
            }
        }

        System.out.println("MITM завершён. Результаты:\n - mallory_decrypted.txt\n - decrypted_to_bob.txt");
    }
}
