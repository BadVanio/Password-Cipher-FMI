#pragma once
#include "Cipher.h"
#include <string>
#include <stdexcept>

using namespace std;

class TextCodeCipher : public Cipher {
public:
	explicit TextCodeCipher(const string& mapFilePath);
	string encode(const string& text) const override;
	string decode(const string& text) const override;
	virtual ~TextCodeCipher() = default;
private:
	string mapText;
};