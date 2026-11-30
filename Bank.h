#ifndef BANK_H
#define BANK_H

#include <cstddef>
#include <string>
#include <vector>
#include "Account.h"

class Bank {
private:
    std::vector<Account> accounts;
    int nextAccountNumber = 1001;

    void updateNextNumber();

public:
    bool addAccount(const Account& acc);   // false if the number is already used
    int openAccount(const std::string& name, double startBalance);   // returns the new number
    Account* findAccount(int accountNumber);
    std::size_t count() const;

    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
};

#endif