#pragma once
#include <vector>
#include <string>
#include "mathUtils.h"

__int128 read___int128();
void print___int128(__int128 value);

std::string readExistingFilename(const std::string& prompt);
int readMode(const std::string& prompt);
void printCF(const std::vector<__int128>& cf);
void getShamirParams(__int128& a, __int128& b, __int128& p);
