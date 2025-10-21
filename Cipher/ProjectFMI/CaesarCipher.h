#pragma once
#include "Cipher.h"
#include <string>
#include <stdexcept>

using namespace std;

class CaesarCipher : public Cipher {
public:
	explicit CaesarCipher(int shift);
	string encode(const string& text) const override;
	string decode(const string& text) const override;
private:
	int shiftCh;
	static const int startOfAscii = 32;
	static const int endOfAscii = 126;
	static const int range = endOfAscii - startOfAscii + 1;
	char shiftChar(char a, int shift) const;
};