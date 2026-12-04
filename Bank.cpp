#include <algorithm>
#include <fstream>
#include "Bank.h"

void Bank::updateNextNumber() {
    for (const Account& acc : accounts) {
        if (acc.getAccountNumber() >= nextAccountNumber) {
            nextAccountNumber = acc.getAccountNumber() + 1;
        }
    }
}

bool Bank::addAccount(const Account& acc) {
    if (findAccount(acc.getAccountNumber()) != nullptr) {
        return false;
    }
    accounts.push_back(acc);
    updateNextNumber();
    return true;
}

int Bank::openAccount(const std::string& name, double startBalance, const std::string& pin) {
    int number = nextAccountNumber;
    accounts.push_back(Account(name, number, startBalance, pin));
    nextAccountNumber = number + 1;
    return number;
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
            break;
        }
        accounts.push_back(acc);
    }
    updateNextNumber();
    return !accounts.empty();
}
bool Bank::transfer(int fromNumber, int toNumber, double amount) {
    if (fromNumber == toNumber) {
        return false;
    }
    Account* from = findAccount(fromNumber);
    Account* to = findAccount(toNumber);
    if (from == nullptr || to == nullptr) {
        return false;
    }
    if (amount <= 0 || amount > from->getBalance()) {
        return false;
    }
    from->sendTransfer(amount);
    to->receiveTransfer(amount);
    return true;
}

bool Bank::correctAccountNumber(int oldNumber, int newNumber) {
    if (newNumber <= 0 || oldNumber == newNumber) {
        return false;
    }
    Account* acc = findAccount(oldNumber);
    if (acc == nullptr) {
        return false;
    }
    if (findAccount(newNumber) != nullptr) {
        return false;   // the new number belongs to another account
    }
    acc->setAccountNumber(newNumber);
    updateNextNumber();
    return true;
}