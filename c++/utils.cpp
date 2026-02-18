#include "utils.h"
#include <iostream>
#include <fstream>
#include <limits>

__int128 read___int128() {
    std::string s;
    std::cin >> s;
    __int128 value = 0;
    bool neg = false;
    size_t i = 0;
    if (!s.empty() && s[0] == '-') { neg = true; i = 1; }
    for (; i < s.size(); ++i) value = value * 10 + (s[i] - '0');
    if (neg) value = -value;
    return value;
}

void print___int128(__int128 value) {
    if (value == 0) { std::cout << '0'; return; }
    if (value < 0) { std::cout << '-'; value = -value; }
    std::string s;
    while (value > 0) { s.push_back('0' + value % 10); value /= 10; }
    for (auto it = s.rbegin(); it != s.rend(); ++it) std::cout << *it;
}

std::string readExistingFilename(const std::string& prompt) {
    std::string filename;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, filename);
        std::ifstream f(filename, std::ios::binary);
        if (f) return filename;
        std::cout << "Файл \"" << filename << "\" не найден. Попробуйте снова.\n";
    }
}

int readMode(const std::string& prompt) {
    int mode;
    while (true) {
        std::cout << prompt;
        if (std::cin >> mode && (mode == 1 || mode == 2)) break;
        std::cout << "Ошибка ввода. Введите 1 или 2.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return mode;
}

void printCF(const std::vector<__int128>& cf) {
    std::cout << "[";
    for (size_t i = 0; i < cf.size(); ++i) {
        print___int128(cf[i]);
        if (i + 1 < cf.size()) std::cout << ", ";
    }
    std::cout << "]";
}

void getShamirParams(__int128& a, __int128& b, __int128& p) {
    int mode = readMode("Выберите режим:\n1 - ввод параметров вручную\n2 - случайная генерация\n> ");
    if (mode == 1) { a = read___int128(); b = read___int128(); p = read___int128(); return; }
    p = randomPrime(100000, 200000);
    a = randomCoprime(p - 1);
    b = randomCoprime(p - 1);
    std::cout << "Случайно выбрано:\n";
    std::cout << "p = "; print___int128(p); std::cout << "\n";
    std::cout << "a = "; print___int128(a); std::cout << "\n";
    std::cout << "b = "; print___int128(b); std::cout << "\n";
}
