#pragma once
#include "Cipher.h"
#include <vector>
#include <string>

class HillCipher : public Cipher {
public:
	HillCipher(const vector<string>& parameters);
	string encode(const string& text) const override;
	string decode(const string& text) const override;
private:
	int mat[2][2];
	int inv[2][2];
	static int modInv(int a, int m);	
};
