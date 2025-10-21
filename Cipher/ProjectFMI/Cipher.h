#pragma once
#include <string>
#include <cstring>

using namespace std;

class Cipher
{
public:
	virtual string encode(const string& text) const = 0;
	virtual string decode(const string& text) const = 0;
	virtual ~Cipher() {};
};
