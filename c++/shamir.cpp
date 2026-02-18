#include <fstream>
#include <stdexcept>
#include <iostream>
#include <vector>
#include "mathUtils.h"

void saveToBinary(const std::string& filename, const std::vector<__int128>& values, __int128 p) {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Не удалось открыть файл " + filename);

    int bytes = 1;
    if (p > 0xFF) bytes = 2;
    if (p > 0xFFFF) bytes = 4;
    if (p > 0xFFFFFFFF) bytes = 8;

    for (__int128 v : values) {
        for (int i = bytes - 1; i >= 0; --i) {
            unsigned char byte = (v >> (8 * i)) & 0xFF;
            out.write(reinterpret_cast<const char*>(&byte), 1);
        }
    }
}

void shamir(const std::string& inputFile, __int128 a, __int128 b, __int128 p) {
    if (!isPrime(p)) throw std::runtime_error("p должно быть простым");
    if (gcd(a, p - 1) != 1 || gcd(b, p - 1) != 1)
        throw std::runtime_error("a и b должны быть взаимно простыми с p-1");

    __int128 a_inv = modInverse(a, p - 1);
    __int128 b_inv = modInverse(b, p - 1);

    std::ifstream in(inputFile, std::ios::binary);
    if (!in) throw std::runtime_error("Не удалось открыть файл " + inputFile);

    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();

    std::vector<__int128> X1_list, X2_list, X3_list;
    std::vector<unsigned char> decrypted_bytes;

    for (unsigned char c : bytes) {
        __int128 m = c;
        if (m >= p) throw std::runtime_error("Символ >= p, увеличьте p");

        __int128 X1 = powMod(m, a, p);
        __int128 X2 = powMod(X1, b, p);
        __int128 X3 = powMod(X2, a_inv, p);
        __int128 X4 = powMod(X3, b_inv, p);

        X1_list.push_back(X1);
        X2_list.push_back(X2);
        X3_list.push_back(X3);

        decrypted_bytes.push_back(static_cast<unsigned char>(X4));
    }

    saveToBinary("X1.bin", X1_list, p);
    saveToBinary("X2.bin", X2_list, p);
    saveToBinary("X3.bin", X3_list, p);

    std::ofstream out("decrypted.txt", std::ios::binary);
    out.write(reinterpret_cast<const char*>(decrypted_bytes.data()), decrypted_bytes.size());
    out.close();

    std::cout << "Готово! Файлы X1.bin, X2.bin, X3.bin сохранены, decrypted.txt создан.\n";
}

void shamir_mitm(const std::string& inputFile, __int128 a, __int128 b, __int128 p) {
    std::ifstream in(inputFile, std::ios::binary);
    if (!in) throw std::runtime_error("Не удалось открыть входной файл");

    std::ofstream malloryOut("mallory_decrypted.txt", std::ios::binary);
    std::ofstream bobOut("decrypted_to_bob.txt", std::ios::binary);

    char c;
    while (in.get(c)) {
        __int128 m = static_cast<unsigned char>(c);

        __int128 c1 = powMod(m, a, p);

        __int128 mallory = powMod(c1, modInverse(a, p - 1), p);
        malloryOut.put(static_cast<char>(mallory));

        __int128 fake = 42;  
        __int128 bob = powMod(fake, modInverse(b, p - 1), p);
        bobOut.put(static_cast<char>(bob));
    }

    std::cout << "MITM завершён. Результаты:\n"
              << " - mallory_decrypted.txt\n"
              << " - decrypted_to_bob.txt\n";
}
