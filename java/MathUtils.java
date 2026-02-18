import java.math.BigInteger;
import java.util.*;

public class MathUtils {

    private static final Random rnd = new Random();

    public static BigInteger gcd(BigInteger a, BigInteger b) {
        while (!b.equals(BigInteger.ZERO)) {
            BigInteger t = b;
            b = a.mod(b);
            a = t;
        }
        return a;
    }

    public static BigInteger extendedGcd(BigInteger a, BigInteger b, BigInteger[] uv) {
        if (b.equals(BigInteger.ZERO)) {
            uv[0] = BigInteger.ONE;
            uv[1] = BigInteger.ZERO;
            return a;
        }

        BigInteger[] uv1 = new BigInteger[2];
        BigInteger g = extendedGcd(b, a.mod(b), uv1);

        uv[0] = uv1[1];
        uv[1] = uv1[0].subtract(a.divide(b).multiply(uv1[1]));
        return g;
    }

    public static BigInteger modInverse(BigInteger a, BigInteger m) {
        BigInteger[] uv = new BigInteger[2];
        BigInteger g = extendedGcd(a, m, uv);

        if (!g.equals(BigInteger.ONE))
            throw new RuntimeException("Числа не взаимно просты");

        return uv[0].mod(m);
    }

    public static BigInteger powMod(BigInteger base, BigInteger exp, BigInteger mod) {
        BigInteger result = BigInteger.ONE;
        base = base.mod(mod);

        while (exp.compareTo(BigInteger.ZERO) > 0) {
            if (exp.testBit(0)) {
                result = result.multiply(base).mod(mod);
            }
            base = base.multiply(base).mod(mod);
            exp = exp.shiftRight(1);
        }
        return result;
    }

    public static boolean isPrime(BigInteger n) {
        if (n.compareTo(BigInteger.TWO) < 0) return false;
        if (n.equals(BigInteger.TWO)) return true;
        if (!n.testBit(0)) return false;

        for (BigInteger i = BigInteger.valueOf(3);
             i.multiply(i).compareTo(n) <= 0;
             i = i.add(BigInteger.TWO)) {
            if (n.mod(i).equals(BigInteger.ZERO)) return false;
        }
        return true;
    }

    public static BigInteger randomInt(BigInteger min, BigInteger max) {
        BigInteger range = max.subtract(min).add(BigInteger.ONE);
        BigInteger r;
        do {
            r = new BigInteger(range.bitLength(), rnd);
        } while (r.compareTo(range) >= 0);
        return r.add(min);
    }

    public static BigInteger randomPrime(BigInteger min, BigInteger max) {
        while (true) {
            BigInteger n = randomInt(min, max);
            if (isPrime(n)) return n;
        }
    }

    public static BigInteger randomCoprime(BigInteger m) {
        while (true) {
            BigInteger x = randomInt(BigInteger.TWO, m.subtract(BigInteger.ONE));
            if (gcd(x, m).equals(BigInteger.ONE)) return x;
        }
    }

    public static List<BigInteger> continuedFraction(BigInteger a, BigInteger b) {
        List<BigInteger> cf = new ArrayList<>();
        while (!b.equals(BigInteger.ZERO)) {
            BigInteger q = a.divide(b);
            BigInteger r = a.mod(b);
            cf.add(q);
            a = b;
            b = r;
        }
        return cf;
    }

    public static void convergents(List<BigInteger> cf, List<BigInteger> P, List<BigInteger> Q) {
        P.clear();
        Q.clear();

        BigInteger p0 = BigInteger.ZERO, p1 = BigInteger.ONE;
        BigInteger q0 = BigInteger.ONE, q1 = BigInteger.ZERO;

        for (BigInteger a : cf) {
            BigInteger p = a.multiply(p1).add(p0);
            BigInteger q = a.multiply(q1).add(q0);
            P.add(p);
            Q.add(q);
            p0 = p1; p1 = p;
            q0 = q1; q1 = q;
        }
    }

    public static boolean solveDiophantineCF(
            BigInteger a, BigInteger b, BigInteger c,
            BigInteger[] xy) {

        BigInteger g = gcd(a, b);
        if (!c.mod(g).equals(BigInteger.ZERO)) return false;

        BigInteger a1 = a.divide(g);
        BigInteger b1 = b.divide(g);
        BigInteger c1 = c.divide(g);

        List<BigInteger> cf = continuedFraction(a1, b1);
        List<BigInteger> P = new ArrayList<>();
        List<BigInteger> Q = new ArrayList<>();
        convergents(cf, P, Q);

        for (BigInteger p : P) {
            BigInteger x = p.multiply(c1);
            if (c1.subtract(a1.multiply(x)).mod(b1).equals(BigInteger.ZERO)) {
                BigInteger y = c1.subtract(a1.multiply(x)).divide(b1);
                xy[0] = x;
                xy[1] = y;
                return true;
            }
        }
        return false;
    }
}
