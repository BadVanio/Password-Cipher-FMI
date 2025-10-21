#include "ChooseCiper.h"
#include <stdexcept>
#include <string>
#include <vector>
#include "CaesarCipher.h"
#include "TextCodeCipher.h"    
#include "HillCipher.h"


Cipher* ChooseCiper::create(const string& name, const vector<string>& parameters)
{
    if (name == "Caesar") {
        if (parameters.size() != 1)
            throw std::invalid_argument("Caesar needs exactly 1 parameter (shift)");
        int shift = std::atoi(parameters[0].c_str());
        return new CaesarCipher(shift);
    }
    else if (name == "TextCode") {
        if (parameters.size() != 1)
            throw std::invalid_argument("TextCode needs exactly 1 parameter (mapFilePath)");
        return new TextCodeCipher(parameters[0]);
    }
    else if (name == "Hill") {
        if (parameters.size() != 5 || parameters[0] != "2")
            throw std::invalid_argument("Hill needs exactly 5 parameters: size(=2), a11, a12, a21, a22");
        return new HillCipher(parameters);
    }
    else {
        throw std::invalid_argument("Unknown cipher: " + name);
    }
}

