#ifndef BANK_H
#define BANK_H

#include <cstddef>
#include <string>
#include <vector>
#include "Account.h"

class Bank {
private:
    std::vector<Account> accounts;

public:
    bool addAccount(const Account& acc);   // false if the number is already used
    Account* findAccount(int accountNumber);
    std::size_t count() const;

    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
};

#endif