import java.math.BigInteger;
import java.util.Scanner;
import java.util.Random;

public class Menu {

    private static final Scanner sc = new Scanner(System.in);

    public static void expModMenu() {
        System.out.print("Введите a, x, p через пробел: ");
        BigInteger a = sc.nextBigInteger();
        BigInteger x = sc.nextBigInteger();
        BigInteger p = sc.nextBigInteger();

        if (!MathUtils.isPrime(p)) {
            System.out.println("Число p не является простым.");
            return;
        }

        if (!MathUtils.powMod(a, p.subtract(BigInteger.ONE), p)
                .equals(BigInteger.ONE)) {
            System.out.println("Условие теоремы Ферма не выполнено.");
            return;
        }

        BigInteger result = MathUtils.powMod(a, x, p);
        System.out.println("a^x mod p = " + result);
    }

    public static void euclidModMenu() {
        System.out.print("Введите c и m: ");
        BigInteger c = sc.nextBigInteger();
        BigInteger m = sc.nextBigInteger();

        BigInteger[] uv = new BigInteger[2];
        BigInteger g = MathUtils.extendedGcd(c, m, uv);

        System.out.println("gcd = " + g);
        if (!g.equals(BigInteger.ONE)) {
            System.out.println("Обратного числа не существует.");
            return;
        }

        BigInteger d = uv[0].mod(m);
        System.out.println("Обратное число: " + d);
    }

    public static void modInverseMenu() {
        System.out.print("Введите a и модуль m: ");
        BigInteger a = sc.nextBigInteger();
        BigInteger m = sc.nextBigInteger();

        try {
            BigInteger inv = MathUtils.modInverse(a, m);
            System.out.println("Обратное к " + a + " mod " + m + " = " + inv);
        } catch (Exception e) {
            System.out.println("Ошибка: " + e.getMessage());
        }
    }

    public static void solveDiophantineMenu() {
        System.out.print("Введите a, b, c: ");
        BigInteger a = sc.nextBigInteger();
        BigInteger b = sc.nextBigInteger();
        BigInteger c = sc.nextBigInteger();

        BigInteger[] xy = new BigInteger[2];
        if (MathUtils.solveDiophantineCF(a, b, c, xy)) {
            System.out.println("x = " + xy[0] + ", y = " + xy[1]);
        } else {
            System.out.println("Решений нет.");
        }
    }

    public static void chainFractionMenu() {
        System.out.print("Введите числитель a: ");
        BigInteger a = sc.nextBigInteger();
        System.out.print("Введите знаменатель b: ");
        BigInteger b = sc.nextBigInteger();

        if (b.equals(BigInteger.ZERO)) {
            System.out.println("Знаменатель не может быть 0.");
            return;
        }

        var cf = MathUtils.continuedFraction(a, b);
        System.out.print("Цепная дробь " + a + "/" + b + " = ");
        System.out.println(cf);
    }


    public static void cryptShamir() {
    System.out.print("Введите имя файла: ");
    String file = sc.next();

    System.out.print("Хотите сгенерировать случайные параметры? (y/n): ");
    String choice = sc.next();

    BigInteger a, b, p;

    if (choice.equalsIgnoreCase("y")) {
        p = BigInteger.probablePrime(16, new Random()); 
        do {
            a = new BigInteger(p.bitLength() - 1, new Random());
        } while (!MathUtils.gcd(a, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE));
        do {
            b = new BigInteger(p.bitLength() - 1, new Random());
        } while (!MathUtils.gcd(b, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE));

        System.out.println("Сгенерированы параметры:");
        System.out.println("p = " + p);
        System.out.println("a = " + a);
        System.out.println("b = " + b);

    } else {
        System.out.print("Введите a b p: ");
        a = sc.nextBigInteger();
        b = sc.nextBigInteger();
        p = sc.nextBigInteger();
    }

    try {
        Shamir.shamir(file, a, b, p);
    } catch (Exception e) {
        System.out.println("Ошибка: " + e.getMessage());
    }
}




    public static void mitmMenu() {
    System.out.print("Введите имя файла: ");
    String file = sc.next();

    System.out.print("Хотите сгенерировать случайные параметры? (y/n): ");
    String choice = sc.next();

    BigInteger a, b, p;

    if (choice.equalsIgnoreCase("y")) {
        p = BigInteger.probablePrime(16, new Random());
        do {
            a = new BigInteger(p.bitLength() - 1, new Random());
        } while (!MathUtils.gcd(a, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE));
        do {
            b = new BigInteger(p.bitLength() - 1, new Random());
        } while (!MathUtils.gcd(b, p.subtract(BigInteger.ONE)).equals(BigInteger.ONE));

        System.out.println("Сгенерированы параметры:");
        System.out.println("p = " + p);
        System.out.println("a = " + a);
        System.out.println("b = " + b);

    } else {
        System.out.print("Введите a b p: ");
        a = sc.nextBigInteger();
        b = sc.nextBigInteger();
        p = sc.nextBigInteger();
    }

    try {
        Shamir.shamirMITM(file, a, b, p);
    } catch (Exception e) {
        System.out.println("Ошибка: " + e.getMessage());
    }
}

}

