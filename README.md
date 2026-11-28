\# Bank Account Simulator



A console bank simulator written in C++. You can open accounts, deposit, withdraw, and view balances and transaction history. Data is saved to `account.txt` when you exit.



\## Files



\- `Account.h` / `Account.cpp`: a single account, with its balance and transaction history

\- `Bank.h` / `Bank.cpp`: a collection of accounts, with saving and loading

\- `main.cpp`: the menu the user interacts with



\## Build and run



Requires `g++` (for example, MinGW or MSYS2 on Windows).



```powershell

g++ main.cpp Bank.cpp Account.cpp -o bank.exe

.\\bank.exe

```



\## Menu



| Option | Action |

|---|---|

| 1 | Open a new account (name, account number, starting balance) |

| 2 | Deposit into an account |

| 3 | Withdraw from an account |

| 4 | Show an account's balance |

| 5 | Show an account's transaction history |

| 6 | Show account details |

| 0 | Save (if anything changed) and exit |



\## Data file



`account.txt` is created in the folder you run the program from. Each account is saved as a block:



```

Ayush More

1001 550.00

Deposit 50.00 550.00

\---

Riya Shah

1002 225.00

```



The file is listed in `.gitignore`, so personal data is never committed.

