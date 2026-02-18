#include <iostream>
#include <string>
#include <limits>
#include <fstream>

#include "mathUtils.h"
#include "shamir.h"
#include "utils.h"

void expModMenu() {
    __int128 a, x, p;

    std::cout << "Введите a, x, p через пробел: ";
    a = read___int128();
    x = read___int128();
    p = read___int128();

    if (!isPrime(p)) {
        std::cout << "Число p не является простым.\n";
        return;
    }

    if (powMod(a, p - 1, p) != 1) {
        std::cout << "Условие теоремы Ферма не выполнено.\n";
        return;
    }

    __int128 result = powMod(a, x, p);
    std::cout << "a^x mod p = ";
    print___int128(result);
    std::cout << "\n";
}

void euclidModMenu() {
    __int128 c, m;
    std::cout << "Введите c и m: ";
    c = read___int128();
    m = read___int128();

    __int128 u, v;
    __int128 g = extendedGcd(c, m, u, v);

    std::cout << "gcd = ";
    print___int128(g);
    std::cout << "\n";

    if (g != 1) {
        std::cout << "Обратного числа не существует.\n";
        return;
    }

    __int128 d = (u % m + m) % m;

    std::cout << "Обратное число: ";
    print___int128(d);
    std::cout << "\n";
}


void modInverseMenu() {
    __int128 a, m;
    std::cout << "Введите a и модуль m: ";
    a = read___int128();
    m = read___int128();

    try {
        __int128 inv = modInverse(a, m);
        std::cout << "Обратное к ";
        print___int128(a);
        std::cout << " mod ";
        print___int128(m);
        std::cout << " = ";
        print___int128(inv);
        std::cout << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }
}

void cryptShamir() {
    std::string filename;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    while (true) {
        std::cout << "Введите имя файла: ";
        std::getline(std::cin, filename);

        std::ifstream test(filename, std::ios::binary);
        if (test) break;

        std::cout << "Файл не найден.\n";
    }

    __int128 a, b, p;

    int mode;
    while (true) {
        std::cout << "Режим:\n1 - вручную\n2 - случайно\n> ";
        if (std::cin >> mode && (mode == 1 || mode == 2)) break;
        std::cout << "Ошибка ввода.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (mode == 1) {
        std::cout << "Введите a b p: ";
        a = read___int128();
        b = read___int128();
        p = read___int128();
    } else {
        p = randomPrime(100000, 200000);
        a = randomCoprime(p - 1);
        b = randomCoprime(p - 1);

        std::cout << "p = "; print___int128(p); std::cout << "\n";
        std::cout << "a = "; print___int128(a); std::cout << "\n";
        std::cout << "b = "; print___int128(b); std::cout << "\n";
    }

    shamir(filename, a, b, p);
}

void solveDiophantineMenu() {
    std::cout << "Введите a, b, c для уравнения a*x + b*y = c:\n> ";
    __int128 a, b, c;
    a = read___int128();
    b = read___int128();
    c = read___int128();

    __int128 x0, y0;
    bool hasSolution = solveDiophantineCF(a, b, c, x0, y0);

    if (hasSolution) {
        std::cout << "\n=== Решение ===\n";
        std::cout << "x = "; print___int128(x0);
        std::cout << ", y = "; print___int128(y0);
        std::cout << "\n";
    } else {
        std::cout << "\nРешений нет.\n";
    }
}

void chainFractionMenu() {
    __int128 a, b;

    std::cout << "Введите числитель a: ";
    a = read___int128();
    std::cout << "Введите знаменатель b: ";
    b = read___int128();

    if (b == 0) {
        std::cout << "Знаменатель не может быть 0.\n";
        return;
    }

    auto cf = continuedFraction(a, b);

    std::cout << "Цепная дробь ";
    print___int128(a);
    std::cout << "/";
    print___int128(b);
    std::cout << " = [";

    for (size_t i = 0; i < cf.size(); i++) {
        print___int128(cf[i]);
        if (i + 1 < cf.size()) std::cout << ", ";
    }
    std::cout << "]\n";
}

void mitmMenu() {
    std::string filename;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    while (true) {
        std::cout << "Введите имя файла для MITM: ";
        std::getline(std::cin, filename);

        std::ifstream test(filename, std::ios::binary);
        if (test) break;
        std::cout << "Файл не найден.\n";
    }

    __int128 a, b, p;

    int mode;
    while (true) {
        std::cout << "Режим:\n1 - вручную\n2 - случайно\n> ";
        if (std::cin >> mode && (mode == 1 || mode == 2)) break;
        std::cout << "Ошибка ввода.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (mode == 1) {
        std::cout << "Введите a b p: ";
        a = read___int128();
        b = read___int128();
        p = read___int128();
    } else {
        p = randomPrime(100000, 200000);
        a = randomCoprime(p - 1);
        b = randomCoprime(p - 1);

        std::cout << "p = "; print___int128(p); std::cout << "\n";
        std::cout << "a = "; print___int128(a); std::cout << "\n";
        std::cout << "b = "; print___int128(b); std::cout << "\n";
    }

    shamir_mitm(filename, a, b, p);
}
