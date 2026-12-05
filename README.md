\# Bank Account Simulator



A console bank simulator written in C++. You can open accounts, deposit, withdraw, transfer money between accounts, change a PIN, and view balances and transaction history. Data is saved to `account.txt` when you exit.



\## Files



\- `Account.h` / `Account.cpp`: a single account, with its balance, PIN, and transaction history

\- `Bank.h` / `Bank.cpp`: a collection of accounts, with numbering, transfers, and saving and loading

\- `main.cpp`: the menu the user interacts with

\- `test\_bank.cpp`: tests for the account rules, numbering, saving and loading, transfers, and account number correction



\## Build and run



Requires `g++` (for example, MinGW or MSYS2 on Windows).



```powershell

g++ main.cpp Bank.cpp Account.cpp -o bank.exe

.\\bank.exe

```



\## Run the tests



```powershell

g++ test\_bank.cpp Bank.cpp Account.cpp -o test\_bank.exe

.\\test\_bank.exe

```



You should see `All tests passed.`



\## Checking an account



Before any transaction on an account, the program asks for:



1\. The account number, entered twice. If the two entries differ, the process stops.

2\. Confirmation of the account holder's name. Answering `n` stops the process.

3\. The account's PIN. A wrong PIN stops the process.



Every action on an account uses these checks, including deposits, withdrawals, balances, history, account details, transfers, and changing the PIN.



\## Menu



| Option | Action |

|---|---|

| 1 | Open a new account (name, starting balance, and a 4-digit PIN). The account number is assigned automatically. |

| 2 | Deposit into an account |

| 3 | Withdraw from an account |

| 4 | Show an account's balance |

| 5 | Show an account's transaction history |

| 6 | Show account details |

| 7 | Transfer money from one account to another |

| 8 | Correct a wrong account number |

| 9 | Change an account's PIN (the current PIN is required) |

| 0 | Save (if anything changed) and exit |



\## PINs



Each account has a 4-digit PIN, set when the account is opened. Accounts created before PINs were added use the default PIN `0000`. Use option 9 to change it.



PINs are stored as plain text in `account.txt`. This is fine for a practice project, but a real system would store a hash instead.



\## Transfers



A transfer needs a source account, a destination account, and a positive amount. The transfer is rejected, and no balances change, if:

\- the two account numbers are the same

\- either account doesn't exist

\- the amount is zero or negative

\- the source account doesn't have enough money



Before the money moves, the program shows the amount and both account holders and asks for a final `y/n` confirmation. A successful transfer is recorded in both histories: `TransferOut` on the source account and `TransferIn` on the destination.



\## Data file



`account.txt` is created in the folder you run the program from. Each account is saved as a block, and blocks are separated by a `---` line. The account line holds the number, balance, and PIN:



```

Alpha

1006 60.00 0000

TransferOut 40.00 60.00

\---

Beta

1007 40.00 1234

TransferIn 40.00 40.00

```



The file is listed in `.gitignore`, so personal data is never committed.

