#include "HillCipher.h"
#include <stdexcept>


HillCipher::HillCipher(const vector<string>& parameters)
{
    if (parameters.size() != 5 || parameters[0] != "2")
        throw std::invalid_argument("Matrix should be 2x2");
    int a = atoi(parameters[1].c_str());
    int b = atoi(parameters[2].c_str());
    int c = atoi(parameters[3].c_str());
    int d = atoi(parameters[4].c_str());

    int determinant = (a * d - b * c) % 26;
    if (determinant < 0) determinant += 26;

    int inverseDet = modInv(determinant, 26);
    if (inverseDet < 0)
        throw std::invalid_argument("Matrix not inversable");

    mat[0][0] = a;
    mat[0][1] = b;
    mat[1][0] = c;
    mat[1][1] = d;

    inv[0][0] = (d * inverseDet) % 26;
    inv[0][1] = ((-b) * inverseDet % 26 + 26) % 26;
    inv[1][0] = ((-c) * inverseDet % 26 + 26) % 26;
    inv[1][1] = (a * inverseDet) % 26;
}

string HillCipher::encode(const string& text) const
{
    string up;
    for (char c : text) {
        if (c < 'A' || c > 'B')
            throw std::invalid_argument("Symbol is out of range");
        up += c;
    }
    if (up.size() % 2 != 0)
        up += 'P';//Допълваме ако е нечетна
    
    string output;
    output.reserve(up.size());

    for (int i = 0; i < up.size(); i += 2) {
        int v0 = up[i] - 'A'; 
        int v1 = up[i + 1] - 'A';

        int e0 = (mat[0][0] * v0 + mat[0][1] * v1) % 26;
        int e1 = (mat[1][0] * v0 + mat[1][1] * v1) % 26;

        output += static_cast<char>('A' + e0);
        output += static_cast<char>('A' + e1);
    }
    return output;
}

string HillCipher::decode(const string& text) const
{
    if (text.size() % 2 != 0)
        throw std::invalid_argument("Symbol out of range");
    string output;
    output.reserve(text.size());

    for (size_t i = 0; i < text.size(); i += 2) {
        int v0 = text[i] - 'A';
        int v1 = text[i + 1] - 'A';

        int d0 = (inv[0][0] * v0 + inv[0][1] * v1) % 26;
        int d1 = (inv[1][0] * v0 + inv[1][1] * v1) % 26;

        output += static_cast<char>('A' + d0);
        output += static_cast<char>('A' + d1);
    }
    return output;
}

int HillCipher::modInv(int a, int m = 26)
{
    a %= m;
    if (a < 0) a += m;
    for (int i = 1; i < m; i++) {
        if ((a * i) % m == 1)
            return i;
    }
    return -1;
}
