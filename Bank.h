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
    bool addAccount(const Account& acc);
    int openAccount(const std::string& name, double startBalance, const std::string& pin = "0000");
    Account* findAccount(int accountNumber);
    std::size_t count() const;

    bool correctAccountNumber(int oldNumber, int newNumber);
    bool transfer(int fromNumber, int toNumber, double amount);

    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
};

#endif