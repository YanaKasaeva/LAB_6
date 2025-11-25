#include "Observer.h"
#include <iostream>
#include <fstream>

void ConsoleObserver::onFight(const std::string& attacker, const std::string& defender, bool defenderDied) {
    std::cout << attacker << " attacks " << defender;
    if (defenderDied) {
        std::cout << " and kills!";
    }
    std::cout << std::endl;
}

FileObserver::FileObserver(const std::string& filename) : filename(filename) {}

void FileObserver::onFight(const std::string& attacker, const std::string& defender, bool defenderDied) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << attacker << " attacks " << defender;
        if (defenderDied) {
            file << " and kills!";
        }
        file << std::endl;
    }
}