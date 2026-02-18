#include "mathUtils.h"
#include "utils.h"
#include <random>
#include <ctime>
#include <stdexcept>
#include <iostream>

__int128 gcd(__int128 a, __int128 b) {
    //std::cout << "\nАлгоритм Евклида\n";

    while (b != 0) {
      /*  print___int128(a);
        std::cout << " = ";
        print___int128(a / b);
        std::cout << " * ";
        print___int128(b);
        std::cout << " + ";
        print___int128(a % b);
        std::cout << "\n";
*/
        __int128 t = b;
        b = a % b;
        a = t;
    }

    /*std::cout << "gcd = ";
    print___int128(a);
    std::cout << "\n";*/

    return a;
}

__int128 extendedGcd(__int128 a, __int128 b, __int128& u, __int128& v) {
    if (b == 0) {
        u = 1;
        v = 0;
        return a;
    }

    __int128 u1, v1;
    __int128 g = extendedGcd(b, a % b, u1, v1);

    u = v1;
    v = u1 - (a / b) * v1;

    return g;
}



__int128 modInverse(__int128 a, __int128 m) {

    __int128 u, v;
    __int128 g = extendedGcd(a, m, u, v);

    if (g != 1) throw std::runtime_error("Числа не взаимно просты");

    __int128 res = (u % m + m) % m;

    return res;
}

__int128 powMod(__int128 base, __int128 exp, __int128 mod) {
    //std::cout << "\nБыстрое возведение в степень\n";

    __int128 result = 1;
    base %= mod;

    while (exp > 0) {
        /*std::cout << "exp=";
        print___int128(exp);
        std::cout << " result=";
        print___int128(result);
        std::cout << " base=";
        print___int128(base);
        std::cout << "\n";
*/
        if (exp % 2 == 1) {
            result = (result * base) % mod;
        }

        base = (base * base) % mod;
        exp /= 2;
    }

   /* std::cout << "Итог = ";
    print___int128(result);
    std::cout << "\n";
*/
    return result;
}

bool isPrime(__int128 n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (__int128 i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

__int128 randomInt(__int128 min, __int128 max) {
    static std::mt19937_64 gen(time(nullptr));
    std::uniform_int_distribution<unsigned long long> dist(
        (unsigned long long)min,
        (unsigned long long)max
    );
    return dist(gen);
}

__int128 randomPrime(__int128 min, __int128 max) {
    while (true) {
        __int128 n = randomInt(min, max);
        if (isPrime(n)) return n;
    }
}

__int128 randomCoprime(__int128 m) {
    while (true) {
        __int128 x = randomInt(2, m - 1);
        if (gcd(x, m) == 1) return x;
    }
}

std::vector<__int128> continuedFraction(__int128 a, __int128 b) {
    std::vector<__int128> cf;
    std::cout << "\nЦепная дробь\n";
    while (b != 0) {
        __int128 q = a / b;
        __int128 r = a % b;
        print___int128(a); std::cout << " = "; print___int128(q); std::cout << " * "; print___int128(b); std::cout << " + "; print___int128(r); std::cout << "\n";
        cf.push_back(q);
        a = b; b = r;
    }
    return cf;
}

void convergents(const std::vector<__int128>& cf, std::vector<__int128>& P, std::vector<__int128>& Q) {
    std::cout << "\nСходимые\n";
    P.clear(); Q.clear();
    __int128 p0 = 0, p1 = 1;
    __int128 q0 = 1, q1 = 0;
    for (size_t i = 0; i < cf.size(); i++) {
        __int128 p = cf[i] * p1 + p0;
        __int128 q = cf[i] * q1 + q0;
        std::cout << "k=" << i << " P="; print___int128(p); std::cout << " Q="; print___int128(q); std::cout << "\n";
        P.push_back(p); Q.push_back(q);
        p0 = p1; p1 = p;
        q0 = q1; q1 = q;
    }
}

bool solveDiophantineCF(__int128 a, __int128 b, __int128 c, __int128& x0, __int128& y0) {
    std::cout << "\nДиофантово уравнение\n";
    __int128 g = gcd(a, b);
    if (c % g != 0) { std::cout << "Нет решений\n"; return false; }

    __int128 a1 = a / g, b1 = b / g, c1 = c / g;

    auto cf = continuedFraction(a1, b1);
    std::vector<__int128> P, Q;
    convergents(cf, P, Q);

    std::cout << "\nПроверка\n";
    for (size_t i = 0; i < P.size(); i++) {
        __int128 x_candidate = P[i] * c1;
        std::cout << "x = "; print___int128(x_candidate);
        if ((c1 - a1 * x_candidate) % b1 == 0) {
            std::cout << " подходит\n";
            x0 = x_candidate;
            y0 = (c1 - a1 * x_candidate) / b1;
            return true;
        } else {
            std::cout << " не подходит\n";
        }
    }
    return false;
}