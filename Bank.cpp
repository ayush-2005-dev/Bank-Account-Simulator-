#include <fstream>
#include "Bank.h"

bool Bank::addAccount(const Account& acc) {
    if (findAccount(acc.getAccountNumber()) != nullptr) {
        return false;
    }
    accounts.push_back(acc);
    return true;
}

Account* Bank::findAccount(int accountNumber) {
    for (Account& acc : accounts) {
        if (acc.getAccountNumber() == accountNumber) {
            return &acc;
        }
    }
    return nullptr;
}

std::size_t Bank::count() const {
    return accounts.size();
}

bool Bank::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }
    for (std::size_t i = 0; i < accounts.size(); ++i) {
        if (i > 0) {
            out << "---\n";
        }
        if (!accounts[i].saveTo(out)) {
            return false;
        }
    }
    return true;
}

bool Bank::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        return false;
    }
    accounts.clear();
    while (true) {
        Account acc("", 0, 0.0);
        if (!acc.loadFrom(in)) {
            break;   // no more blocks
        }
        accounts.push_back(acc);
    }
    return !accounts.empty();
}