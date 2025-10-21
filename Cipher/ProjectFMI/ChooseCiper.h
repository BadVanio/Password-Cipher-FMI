#pragma once
#include "Cipher.h"
#include <string>
#include <vector>


class ChooseCiper : public Cipher {
public:
	static Cipher* create(const string& name, const vector<string>& parameters);
};
