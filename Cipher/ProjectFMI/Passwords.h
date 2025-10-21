#pragma once
#include "Cipher.h"
#include <string>
#include <vector>

using namespace std;    

struct PasswordEntry {
    std::string site;
    std::string user;
    std::string password;
};
class Password {
public:
    Password();
    ~Password();
    void create(const string& path, const string& cipherName, const vector<string>& parameters);
    void open(const string& filePath);
    void save(const string& site, const string& user, const string& password);
    void load(const string& site, const string& user = "") const;
    void update(const string& site, const string& user, const string& newPassword);
    void remove(const string& site, const string& user = "");

private:
    string filePath;
    Cipher* cipher;
    vector<PasswordEntry> entries;
    bool isOpen;
    string headLine;
    string serialize() const;
    void deserialize(const string& text);
    void writeFile() const;
};
