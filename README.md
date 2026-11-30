# Bank Account Simulator

A console bank simulator written in C++. You can open accounts, deposit, withdraw, transfer money between accounts, and view balances and transaction history. Data is saved to `account.txt` when you exit.

## Files

- `Account.h` / `Account.cpp`: a single account, with its balance and transaction history
- `Bank.h` / `Bank.cpp`: a collection of accounts, with numbering, transfers, and saving and loading
- `main.cpp`: the menu the user interacts with
- `test_bank.cpp`: tests for the account rules, numbering, saving and loading, and transfers

## Build and run

Requires `g++` (for example, MinGW or MSYS2 on Windows).

```powershell
g++ main.cpp Bank.cpp Account.cpp -o bank.exe
.\bank.exe
```

## Run the tests

```powershell
g++ test_bank.cpp Bank.cpp Account.cpp -o test_bank.exe
.\test_bank.exe
```

You should see `All tests passed.`

## Menu

| Option | Action |
|---|---|
| 1 | Open a new account (name and starting balance). The account number is assigned automatically. |
| 2 | Deposit into an account |
| 3 | Withdraw from an account |
| 4 | Show an account's balance |
| 5 | Show an account's transaction history |
| 6 | Show account details |
| 7 | Transfer money from one account to another |
| 0 | Save (if anything changed) and exit |

## Transfers

A transfer needs a source account, a destination account, and a positive amount. The transfer is rejected, and no balances change, if:
- the two account numbers are the same
- either account doesn't exist
- the amount is zero or negative
- the source account doesn't have enough money

A successful transfer is recorded in both histories: `TransferOut` on the source account and `TransferIn` on the destination.

## Data file

`account.txt` is created in the folder you run the program from. Each account is saved as a block, and blocks are separated by a `---` line:

```
Alpha
1006 60.00
TransferOut 40.00 60.00
---
Beta
1007 40.00
TransferIn 40.00 40.00
```

The file is listed in `.gitignore`, so personal data is never committed.
