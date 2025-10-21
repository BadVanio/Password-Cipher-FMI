#include "TextCodeCipher.h"
#include <fstream>
#include <sstream>

using namespace std;

TextCodeCipher::TextCodeCipher(const string& mapFilePath)
{
	ifstream in(mapFilePath.c_str());
	if (!in.is_open()) {
		throw runtime_error("Cannot open file");
	}
	mapText.assign(
		std::istreambuf_iterator<char>(in),
		std::istreambuf_iterator<char>()
	);
	in.close();

	if (mapText.empty()) {
		throw runtime_error("Text empty");
	}
}



string TextCodeCipher::encode(const string& text) const
{
    if (text.empty()) {
        return "";
    }

    string output;
    output.reserve(text.size() * 3);  

    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        size_t pos = mapText.find(c);
        if (pos == string::npos) {
            throw runtime_error(string("symbol not found in text"));
        }
        output += std::to_string(static_cast<int>(pos));
        if (i + 1 < text.size()) {
            output += ',';
        }
    }

    return output;
}


string TextCodeCipher::decode(const string& text) const 
{
    if (text.empty()) {
        return "";
    }

    string output;
    size_t start = 0;
    while (start < text.size()) {
        size_t comma = text.find(',', start);
        if (comma == string::npos) {
            comma = text.size();
        }

        string token = text.substr(start, comma - start);
        if (token.empty()) {
            throw runtime_error("empty token");
        }

        int idx;
        try {
            idx = std::stoi(token);
        }
        catch (...) {
            throw runtime_error("Invalid index");
        }

        if (idx < 0 || static_cast<size_t>(idx) >= mapText.size()) {
            throw runtime_error("Index out of range");
        }

        output += mapText[static_cast<size_t>(idx)];

        start = comma + 1;
    }

    return output;
}
