#include "CaesarCipher.h"
#include <string>
#include <stdexcept>

CaesarCipher::CaesarCipher(int shift)
	: shiftCh((shift% range + range) % range){}


string CaesarCipher::encode(const string& text) const 
{
	string output = text;

	for (int i = 0; i < text.size(); i++) {
		char c = output[i];
		if (c >= startOfAscii && c <= endOfAscii) {
			output[i] = shiftChar(c, shiftCh);
		}
	}
	return output;
}

string CaesarCipher::decode(const string& text) const
{
	string output = text;

	for (int i = 0; i < text.size(); i++) {
		char c = output[i];
		if (c >= startOfAscii && c <= endOfAscii) {
			output[i] = shiftChar(c, -shiftCh);
		}
	}
	return output;
}

char CaesarCipher::shiftChar(char a, int shift) const
{
	if (a < startOfAscii || a > endOfAscii) {
		throw std::out_of_range("Char out of range");
	}
	int pos = a - startOfAscii;
	pos = (pos + shift) % range;
	if (pos < 0) pos += range;//Ако е отрицателно
	return static_cast<char>(pos + startOfAscii);
}
