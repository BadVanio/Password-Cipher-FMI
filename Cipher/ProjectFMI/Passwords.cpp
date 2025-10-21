#include "Passwords.h"
#include "ChooseCiper.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

using namespace std;

static vector<string> split(const string& s, char delim) {
    vector<string> result;
    size_t start = 0;
    while (start < s.size()) {
        size_t pos = s.find(delim, start);
        if (pos == string::npos) {
            result.push_back(s.substr(start));
            break;
        }
        result.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return result;
}
Password::Password()
    : cipher(nullptr), isOpen(false)
{}

Password::~Password()
{
    delete cipher;
}

void Password::create(const string& path, const string& cipherName, const vector<string>& parameters)
{
    delete cipher;
    entries.clear();
    filePath = path;

    cipher = ChooseCiper::create(cipherName, parameters);

    headLine = cipherName;
    for (auto& p : parameters) {
        headLine += " " + p;
    }

    isOpen = true;
    writeFile();
}
void Password::open(const string& path)
{
    ifstream in(path.c_str());
    if (!in.is_open()) {
        throw runtime_error("Cannot open file");
    }
    filePath = path;

    getline(in, headLine);
    auto tokens = split(headLine, ' ');
    if (tokens.empty()) {
        throw runtime_error("Empty header");
    }
    string cipherName = tokens[0];
    vector<string> params(tokens.begin() + 1, tokens.end());

    delete cipher;
    cipher = ChooseCiper::create(cipherName, params);

    string crypt;
    getline(in, crypt, '\0');
    in.close();

    string plain = cipher->decode(crypt);
    deserialize(plain);
    isOpen = true;
}
void Password::save(const string& site,
    const string& user,
    const string& password)
{
    if (!isOpen) {
        throw runtime_error("Theres not an open file");
    }
    if (site.find(',') != string::npos ||
        user.find(',') != string::npos ||
        password.find(',') != string::npos)
    {
        throw runtime_error("site/user/password cannot contain comma");
    }

    entries.push_back({ site, user, password });
    writeFile();
}

void Password::load(const string& site, const string& user) const
{
    if (!isOpen) {
        throw runtime_error("No file open");
    }
    for (auto& e : entries) {
        if (e.site == site && (user.empty() || e.user == user)) {
            cout << e.site << ", " << e.user << ", " << e.password << endl;
        }
    }
}

void Password::update(const string& site, const string& user, const string& newPassword)
{
    if (!isOpen) {
        throw runtime_error("No file open");
    }
    for (auto& e : entries) {
        if (e.site == site && e.user == user) {
            if (e.password == newPassword) {
                cout << "New pass matches old";
                return;
            }
            e.password = newPassword;
            writeFile();
            return;
        }
    }
    cout << "No such record";
}

void Password::remove(const string& site, const string& user)
{
    if (!isOpen) {
        throw runtime_error("No file open");
    }
    bool any = false;
    for (auto it = entries.begin(); it != entries.end();) {
        if (it->site == site && (user.empty() || it->user == user)) {
            it = entries.erase(it);
            any = true;
        }
        else {
            it++;
        }
    }
    if (any) {
        writeFile();
    }
}

string Password::serialize() const
{
    string output;
    for (auto& e : entries) {
        output += e.site + ", " + e.user + ", " + e.password + '\n';
    }
    return output;
}

void Password::deserialize(const string& text)
{
    entries.clear();
    size_t pos = 0;
    while (pos < text.size()) {
        size_t nl = text.find('\n', pos);
        string line = text.substr(pos, nl == string::npos ? text.size() - pos : nl - pos);
        if (!line.empty()) {
            auto parts = split(line, ',');
            if (parts.size() == 3) {
                entries.push_back({ parts[0], parts[1], parts[2] });
            }
        }
        if (nl == string::npos) break;
        pos = nl + 1;
    }
}

void Password::writeFile() const
{
    ofstream out(filePath.c_str(), std::ios::trunc);
    if (!out.is_open()) {
        throw runtime_error("Cannot save file");
    }
    out << headLine << endl;
    string plain = serialize();
    string crypt = cipher->encode(plain);
    out << crypt;
}


