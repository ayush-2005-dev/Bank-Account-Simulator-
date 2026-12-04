#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include "Account.h"

Account::Account(const std::string& name, int accountNumber, double initialBalance,
                 const std::string& pin)
    : name(name), accountNumber(accountNumber), balance(initialBalance), pin(pin) {}

std::string Account::getName() const {
    return name;
}

int Account::getAccountNumber() const {
    return accountNumber;
}

double Account::getBalance() const {
    return balance;
}

const std::vector<Transaction>& Account::getHistory() const {
    return history;
}

bool Account::deposit(double amount) {
    if (amount <= 0) {
        return false;
    }
    balance += amount;
    history.push_back({"Deposit", amount, balance});
    return true;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > balance) {
        return false;
    }
    balance -= amount;
    history.push_back({"Withdrawal", amount, balance});
    return true;
}

void Account::printHistory() const {
    std::cout << "Transaction history for " << name
              << " (#" << accountNumber << ")\n";

    if (history.empty()) {
        std::cout << "  No transactions yet.\n";
        return;
    }

    std::cout << std::left << std::setw(14) << "Type"
              << std::right << std::setw(12) << "Amount"
              << std::setw(16) << "Balance after" << "\n";
    std::cout << std::string(42, '-') << "\n";

    for (const Transaction& t : history) {
        std::cout << std::left << std::setw(14) << t.type
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(12) << t.amount
                  << std::setw(16) << t.balanceAfter << "\n";
    }
}

bool Account::saveTo(std::ostream& out) const {
    out << std::fixed << std::setprecision(2);
    out << name << "\n";
    out << accountNumber << " " << balance << " " << pin << "\n";
    for (const Transaction& t : history) {
        out << t.type << " " << t.amount << " " << t.balanceAfter << "\n";
    }
    return static_cast<bool>(out);
}

bool Account::loadFrom(std::istream& in) {
    if (!std::getline(in, name)) {
        return false;
    }
    std::string header;
    if (!std::getline(in, header)) {
        return false;
    }
    std::istringstream fields(header);
    if (!(fields >> accountNumber >> balance)) {
        return false;
    }
    if (!(fields >> pin)) {
        pin = "0000";   // older files have no PIN
    }

    history.clear();
    std::string line;
    while (std::getline(in, line) && line != "---") {
        std::istringstream entry(line);
        Transaction t;
        if (entry >> t.type >> t.amount >> t.balanceAfter) {
            history.push_back(t);
        }
    }
    return true;
}

bool Account::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }
    return saveTo(out);
}

bool Account::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in) {
        return false;   // no file yet, keep the current data
    }
    return loadFrom(in);
}
bool Account::sendTransfer(double amount) {
    if (amount <= 0 || amount > balance) {
        return false;
    }
    balance -= amount;
    history.push_back({"TransferOut", amount, balance});
    return true;
}

bool Account::receiveTransfer(double amount) {
    if (amount <= 0) {
        return false;
    }
    balance += amount;
    history.push_back({"TransferIn", amount, balance});
    return true;
}

void Account::setAccountNumber(int newNumber) {
    accountNumber = newNumber;
}
bool Account::checkPin(const std::string& attempt) const {
    return attempt == pin;
}

void Account::setPin(const std::string& newPin) {
    pin = newPin;
}