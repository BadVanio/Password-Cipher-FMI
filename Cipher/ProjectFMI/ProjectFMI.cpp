#include "Passwords.h"
#include "ChooseCiper.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>

int main() {
    Password store;
    std::string line;

    std::cout << ">> ";
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            std::cout << ">> ";
            continue;
        }

        // Парсваме командата по спейс
        std::istringstream iss(line);
        std::vector<std::string> args;
        std::string token;
        while (iss >> token) {
            args.push_back(token);
        }

        try {
            const std::string& cmd = args[0];

            if (cmd == "create") {
                if (args.size() < 4)
                    throw std::invalid_argument("Usage: create <file> <cipher> <params>");
                std::string file = args[1];
                std::string cipher = args[2];
                std::vector<std::string> params(args.begin() + 3, args.end());
                store.create(file, cipher, params);
            }
            else if (cmd == "open") {
                if (args.size() != 2)
                    throw std::invalid_argument("Usage: open <file>");
                store.open(args[1]);
            }
            else if (cmd == "save") {
                if (args.size() != 4)
                    throw std::invalid_argument("Usage: save <site> <user> <password>");
                store.save(args[1], args[2], args[3]);
            }
            else if (cmd == "load") {
                if (args.size() == 2) {
                    store.load(args[1]);
                }
                else if (args.size() == 3) {
                    store.load(args[1], args[2]);
                }
                else {
                    throw std::invalid_argument("Usage: load <site> [user]");
                }
            }
            else if (cmd == "update") {
                if (args.size() != 4)
                    throw std::invalid_argument("Usage: update <site> <user> <new-password>");
                store.update(args[1], args[2], args[3]);
            }
            else if (cmd == "delete") {
                if (args.size() == 2) {
                    store.remove(args[1]);
                }
                else if (args.size() == 3) {
                    store.remove(args[1], args[2]);
                }
                else {
                    throw std::invalid_argument("Usage: delete <site> [user]");
                }
            }
            else if (cmd == "exit" || cmd == "quit") {
                break;
            }
            else {
                std::cerr << "Unknown command: " << cmd << "\n";
            }
        }
        catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
        }

        std::cout << ">> ";
    }

    return 0;
}
