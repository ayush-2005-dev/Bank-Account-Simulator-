#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include "Bank.h"

// Reads a double. If the input isn't a number, clears the error and discards the bad line.
bool readAmount(double& value) {
    if (std::cin >> value) {
        return true;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

// Reads an integer. Returns false and clears the error if the input isn't a number.
bool readInt(int& value) {
    if (std::cin >> value) {
        return true;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

// Shows the account's name and number and asks the user to confirm it.
bool confirmAccount(const Account& acc) {
    std::cout << "Found: " << acc.getName() << " (#" << acc.getAccountNumber()
              << "). Is this the right account? (y/n): ";
    std::string answer;
    std::cin >> answer;
    return answer == "y" || answer == "Y";
}

// Asks for an account number, finds the account, and confirms it with the user.
Account* chooseAccount(Bank& bank) {
    int number;
    std::cout << "Account number: ";
    if (!readInt(number)) {
        std::cout << "Please enter a number.\n";
        return nullptr;
    }
    Account* acc = bank.findAccount(number);
    if (acc == nullptr) {
        std::cout << "No account with that number.\n";
        return nullptr;
    }
    if (!confirmAccount(*acc)) {
        std::cout << "Cancelled. Please enter the account number again.\n";
        return nullptr;
    }
    return acc;
}

// Keeps asking until a valid account is entered.
// Returns nullptr if the user types 0 to cancel.
Account* askAccount(Bank& bank, const std::string& prompt, int notThisNumber = -1) {
    while (true) {
        int number;
        std::cout << prompt << " (0 to cancel): ";
        if (!readInt(number)) {
            std::cout << "Please enter a number.\n";
            continue;
        }
        if (number == 0) {
            return nullptr;
        }
        if (number == notThisNumber) {
            std::cout << "Cannot transfer to the same account.\n";
            continue;
        }
        Account* acc = bank.findAccount(number);
        if (acc != nullptr) {
            return acc;
        }
        std::cout << "No account with that number. Try again.\n";
    }
}

int main() {
    const std::string dataFile = "account.txt";
    Bank bank;
    bool changed = false;

    if (bank.load(dataFile)) {
        std::cout << "Loaded " << bank.count() << " account(s).\n";
    } else {
        std::string name;
        double startBalance;

        std::cout << "No saved accounts found. Let's create one.\n";
        std::cout << "Name: ";
        std::getline(std::cin >> std::ws, name);
        std::cout << "Starting balance: ";
        std::cin >> startBalance;

        int number = bank.openAccount(name, startBalance);
        changed = true;
        std::cout << "Account opened. Your account number is " << number << ".\n";
    }

    int choice = 0;
    do {
        std::cout << "\n1. Open account\n"
                  << "2. Deposit\n"
                  << "3. Withdraw\n"
                  << "4. Show balance\n"
                  << "5. Show history\n"
                  << "6. Account details\n"
                  << "7. Transfer\n"
                  << "8. Correct an account number\n"
                  << "0. Exit\n"
                  << "Choice: ";

        if (!readInt(choice)) {
            std::cout << "Please enter a number from the menu.\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            std::string name;
            double startBalance;
            std::cout << "Name: ";
            std::getline(std::cin >> std::ws, name);
            std::cout << "Starting balance: ";
            if (!readAmount(startBalance)) {
                std::cout << "Please enter a number.\n";
                continue;
            }
            int number = bank.openAccount(name, startBalance);
            changed = true;
            std::cout << "Account opened. Your account number is " << number << ".\n";

        } else if (choice == 7) {
            Account* from = askAccount(bank, "From account number");
            if (from == nullptr) {
                std::cout << "Transfer cancelled.\n";
                continue;
            }

            Account* to = askAccount(bank, "To account number", from->getAccountNumber());
            if (to == nullptr) {
                std::cout << "Transfer cancelled.\n";
                continue;
            }

            double amount;
            while (true) {
                std::cout << "Amount (0 to cancel): ";
                if (!readAmount(amount)) {
                    std::cout << "Please enter a number.\n";
                    continue;
                }
                if (amount < 0) {
                    std::cout << "Amount must be positive.\n";
                    continue;
                }
                if (amount > from->getBalance()) {
                    std::cout << "Insufficient balance.\n";
                    continue;
                }
                break;
            }
            if (amount == 0) {
                std::cout << "Transfer cancelled.\n";
                continue;
            }

            // Show who will receive the money so a wrong digit is easy to spot
            std::cout << std::fixed << std::setprecision(2)
                      << "\nTransfer " << amount << " from " << from->getName()
                      << " to " << to->getName()
                      << " (account " << to->getAccountNumber() << ")\n"
                      << "Confirm? (y/n): ";
            char confirm;
            std::cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                if (bank.transfer(from->getAccountNumber(), to->getAccountNumber(), amount)) {
                    changed = true;
                    std::cout << "Transfer successful.\n";
                } else {
                    std::cout << "Transfer failed.\n";
                }
            } else {
                std::cout << "Transfer cancelled.\n";
            }

        } else if (choice == 8) {
            int oldNumber, newNumber;
            std::cout << "Current (wrong) account number: ";
            if (!readInt(oldNumber)) {
                std::cout << "Please enter a number.\n";
                continue;
            }
            Account* acc = bank.findAccount(oldNumber);
            if (acc == nullptr) {
                std::cout << "No account with that number.\n";
                continue;
            }
            std::cout << "Found: " << acc->getName() << ". Correct account number: ";
            if (!readInt(newNumber)) {
                std::cout << "Please enter a number.\n";
                continue;
            }
            if (bank.correctAccountNumber(oldNumber, newNumber)) {
                changed = true;
                std::cout << "Account number changed from " << oldNumber
                          << " to " << newNumber << ".\n";
            } else {
                std::cout << "Correction failed: the new number must be positive, different, "
                          << "and not used by another account.\n";
            }

        } else if (choice >= 2 && choice <= 6) {
            Account* acc = chooseAccount(bank);
            if (acc == nullptr) {
                continue;
            }
            if (choice == 2) {
                double amount;
                std::cout << "Amount: ";
                if (!readAmount(amount)) {
                    std::cout << "Please enter a number.\n";
                } else if (acc->deposit(amount)) {
                    changed = true;
                    std::cout << "Deposit successful.\n";
                } else {
                    std::cout << "Invalid amount.\n";
                }
            } else if (choice == 3) {
                double amount;
                std::cout << "Amount: ";
                if (!readAmount(amount)) {
                    std::cout << "Please enter a number.\n";
                } else if (acc->withdraw(amount)) {
                    changed = true;
                    std::cout << "Withdrawal successful.\n";
                } else {
                    std::cout << "Withdrawal failed: invalid amount or insufficient funds.\n";
                }
            } else if (choice == 4) {
                std::cout << std::fixed << std::setprecision(2)
                          << "Balance: " << acc->getBalance() << "\n";
            } else if (choice == 5) {
                acc->printHistory();
            } else {
                std::cout << "Name: " << acc->getName() << "\n"
                          << "Account number: " << acc->getAccountNumber() << "\n"
                          << std::fixed << std::setprecision(2)
                          << "Balance: " << acc->getBalance() << "\n";
            }

        } else if (choice != 0) {
            std::cout << "Unknown option.\n";
        }
    } while (choice != 0);

    if (changed) {
        if (bank.save(dataFile)) {
            std::cout << "Changes saved.\n";
        } else {
            std::cout << "Could not save accounts.\n";
        }
    } else {
        std::cout << "No changes to save.\n";
    }
    std::cout << "Goodbye.\n";
    return 0;
}