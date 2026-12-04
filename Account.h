#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iosfwd>
#include <string>
#include <vector>

struct Transaction {
    std::string type;   // "Deposit", "Withdrawal", "TransferOut", or "TransferIn"
    double amount;
    double balanceAfter;
};

class Account {
private:
    std::string name;
    int accountNumber;
    double balance;
    std::string pin;
    std::vector<Transaction> history;

public:
    Account(const std::string& name, int accountNumber, double initialBalance,
            const std::string& pin = "0000");

    std::string getName() const;
    int getAccountNumber() const;
    double getBalance() const;
    const std::vector<Transaction>& getHistory() const;

    bool checkPin(const std::string& attempt) const;
    void setPin(const std::string& newPin);
    void setAccountNumber(int newNumber);

    bool deposit(double amount);
    bool withdraw(double amount);
    bool sendTransfer(double amount);
    bool receiveTransfer(double amount);

    void printHistory() const;
    bool save(const std::string& filename) const;
    bool load(const std::string& filename);
    bool saveTo(std::ostream& out) const;
    bool loadFrom(std::istream& in);
};

#endif