#ifndef BANK_H
#define BANK_H

#include <stddef.h>

#define NAME_LEN 100
#define TYPE_LEN 20

/* Account stored on disk */
typedef struct {
    int id;
    char name[NAME_LEN];
    double balance;
} Account;

/* Transaction stored on disk */
typedef struct {
    int tx_id;
    int from_id;      /* -1 for external (bank) */
    int to_id;        /* -1 for external (bank) */
    double amount;
    char type[TYPE_LEN]; /* "Deposit", "Withdraw", "Transfer" */
} Transaction;

/* ===== Public API used by main.c ====== */

/* Menu actions */
void createAccount(void);
void updateProfile(void);
void showAllAccounts(void);
void depositMoney(void);
void withdrawMoney(void);
void transferMoney(void);
void showAccountDetails(void);
void deleteAccount(void);
void loginMenu(void);
void customerMenu(void);
void managerMenu(void);
void adminMenu(void);

/* Utility (may be useful for tests) */
Account findAccountByID(int id); /* returns account with id==-1 if not found */

#endif /* BANK_H */
