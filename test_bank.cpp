#include <cstdio>
#include <iostream>
#include "Account.h"
#include "Bank.h"

static int failures = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        if (!(cond)) {                                               \
            std::cout << "FAIL line " << __LINE__ << ": " #cond "\n"; \
            ++failures;                                              \
        }                                                            \
    } while (0)

void testAccountRules() {
    Account acc("Test", 1, 100.0);
    CHECK(acc.deposit(50.0));
    CHECK(acc.getBalance() == 150.0);
    CHECK(!acc.deposit(0));
    CHECK(!acc.deposit(-5));
    CHECK(acc.getBalance() == 150.0);
    CHECK(!acc.withdraw(1000.0));
    CHECK(acc.getBalance() == 150.0);
    CHECK(acc.withdraw(150.0));
    CHECK(acc.getBalance() == 0.0);
    CHECK(acc.getHistory().size() == 2);
}

void testNumbering() {
    Bank bank;
    CHECK(bank.openAccount("A", 10) == 1001);
    CHECK(bank.openAccount("B", 10) == 1002);
    CHECK(!bank.addAccount(Account("Dup", 1001, 0)));
    CHECK(bank.count() == 2);
}

void testSaveAndLoad() {
    const char* file = "test_bank_tmp.txt";

    Bank bank;
    bank.openAccount("Ayush More", 500);
    bank.findAccount(1001)->deposit(50);
    bank.openAccount("Riya Shah", 200);
    CHECK(bank.save(file));

    Bank loaded;
    CHECK(loaded.load(file));
    CHECK(loaded.count() == 2);

    Account* a = loaded.findAccount(1001);
    CHECK(a != nullptr);
    if (a != nullptr) {
        CHECK(a->getName() == "Ayush More");
        CHECK(a->getBalance() == 550.0);
        CHECK(a->getHistory().size() == 1);
    }

    CHECK(loaded.openAccount("New", 0) == 1003);
    std::remove(file);
}
void testTransfers() {
    Bank bank;
    bank.openAccount("A", 100);
    bank.openAccount("B", 50);

    CHECK(bank.transfer(1001, 1002, 30));
    CHECK(bank.findAccount(1001)->getBalance() == 70.0);
    CHECK(bank.findAccount(1002)->getBalance() == 80.0);
    CHECK(bank.findAccount(1001)->getHistory().back().type == "TransferOut");
    CHECK(bank.findAccount(1002)->getHistory().back().type == "TransferIn");

    CHECK(!bank.transfer(1001, 1001, 10));     // same account
    CHECK(!bank.transfer(1001, 9999, 10));     // missing destination
    CHECK(!bank.transfer(1001, 1002, 0));      // zero amount
    CHECK(!bank.transfer(1001, 1002, 1000));   // insufficient funds
    CHECK(bank.findAccount(1001)->getBalance() == 70.0);
    CHECK(bank.findAccount(1002)->getBalance() == 80.0);
    CHECK(bank.findAccount(1001)->getHistory().size() == 1);
    CHECK(bank.findAccount(1002)->getHistory().size() == 1);
}
void testCorrectAccountNumber() {
    Bank bank;
    bank.openAccount("A", 10);     // 1001
    bank.openAccount("B", 10);     // 1002

    CHECK(bank.correctAccountNumber(1001, 2001));
    CHECK(bank.findAccount(1001) == nullptr);
    CHECK(bank.findAccount(2001) != nullptr);
    CHECK(bank.findAccount(2001)->getName() == "A");
    CHECK(!bank.correctAccountNumber(2001, 1002));   // 1002 is taken
    CHECK(!bank.correctAccountNumber(2001, 2001));   // same number
    CHECK(!bank.correctAccountNumber(9999, 3001));   // no such account
    CHECK(!bank.correctAccountNumber(2001, 0));      // invalid number
    CHECK(bank.findAccount(2001) != nullptr);
    CHECK(bank.findAccount(1002) != nullptr);
}

int main() {
    testAccountRules();
    testNumbering();
    testSaveAndLoad();
    testTransfers();
    testCorrectAccountNumber();

    if (failures == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    std::cout << failures << " check(s) failed.\n";
    return 1;
}