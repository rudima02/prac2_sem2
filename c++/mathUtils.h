#pragma once
#include <vector>

__int128 gcd(__int128 a, __int128 b);
__int128 extendedGcd(__int128 a, __int128 b, __int128& u, __int128& v);
__int128 modInverse(__int128 a, __int128 m);
__int128 powMod(__int128 base, __int128 exp, __int128 mod);
bool isPrime(__int128 n);
__int128 randomInt(__int128 min, __int128 max);
__int128 randomPrime(__int128 min, __int128 max);
__int128 randomCoprime(__int128 m);

std::vector<__int128> continuedFraction(__int128 a, __int128 b);
void convergents(const std::vector<__int128>& cf, std::vector<__int128>& P, std::vector<__int128>& Q);

bool solveDiophantineCF(__int128 a, __int128 b, __int128 c, __int128& x0, __int128& y0);

void print___int128(__int128 n);
