#include "bank.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ACC_FILE  "accounts.dat"
#define TX_FILE   "transactions.dat"

/* ----- Internal helpers (static) ----- */
static int nextAccountID(void);
static int nextTxID(void);
static void saveAccountRecord(const Account *acc);
static void updateAccountRecord(const Account *acc);
static void appendTransactionRecord(const Transaction *tx);
static void printTransactionRow(const Transaction *tx);

/* ----- Public functions (used by main) ----- */

/* Create a new account: read input, write account & initial deposit tx */
void createAccount(void) {
    Account a;
    a.id = nextAccountID();

    /* read name (allow spaces) */
    printf("\nEnter account holder name: ");
    if (fgets(a.name, NAME_LEN, stdin) == NULL) {
        printf("Input error.\n");
        return;
    }
    /* strip newline */
    size_t ln = strlen(a.name);
    if (ln && a.name[ln-1] == '\n') a.name[ln-1] = '\0';

    printf("Enter initial deposit amount: ");
    if (scanf("%lf", &a.balance) != 1) {
        printf("Invalid number.\n");
        /* clear stdin leftover */
        int c; while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    int c; while ((c = getchar()) != '\n' && c != EOF); /* flush */

    if (a.balance < 0) {
        printf("Initial deposit cannot be negative.\n");
        return;
    }

    saveAccountRecord(&a);
    printf("\nAccount created. ID = %d\n", a.id);

    if (a.balance > 0.0) {
        Transaction tx = { .tx_id = nextTxID(), .from_id = -1, .to_id = a.id, .amount = a.balance };
        strncpy(tx.type, "Deposit", TYPE_LEN-1); tx.type[TYPE_LEN-1] = '\0';
        appendTransactionRecord(&tx);
    }
}
/* Update only the account holder's name */
void updateProfile(void) {
    int id;
    printf("\nEnter account ID: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        int c; while ((c=getchar())!='\n' && c!=EOF);
        return;
    }
    int c; while ((c=getchar())!='\n' && c!=EOF);  /* flush newline */

    Account a = findAccountByID(id);
    if (a.id == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("Current Name: %s\n", a.name);

    printf("Enter new name: ");
    if (fgets(a.name, NAME_LEN, stdin) == NULL) {
        printf("Input error.\n");
        return;
    }

    /* strip newline */
    size_t ln = strlen(a.name);
    if (ln && a.name[ln-1] == '\n')
        a.name[ln-1] = '\0';

    /* Save updated info back to file */
    updateAccountRecord(&a);

    printf("Name updated successfully.\n");
}

/* Show all accounts with balances */
void showAllAccounts(void) {
    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) {
        printf("\nNo accounts yet.\n");
        return;
    }
    Account a;
    printf("\nID\tName\t\tBalance\n");
    printf("------------------------------------\n");
    while (fread(&a, sizeof(Account), 1, f) == 1) {
        printf("%d\t%-15s\t%.2f\n", a.id, a.name, a.balance);
    }
    fclose(f);
}

/* Deposit to an account */
void depositMoney(void) {
    int id;
    double amt;

    printf("\nEnter account ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    printf("Enter amount to deposit: ");
    if (scanf("%lf", &amt) != 1) { printf("Invalid amount.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    int c; while ((c = getchar()) != '\n' && c != EOF); /* flush */

    if (amt <= 0) {
        printf("Amount must be positive.\n");
        return;
    }

    Account a = findAccountByID(id);
    if (a.id == -1) {
        printf("Account not found.\n");
        return;
    }

    a.balance += amt;
    updateAccountRecord(&a);

    Transaction tx = { .tx_id = nextTxID(), .from_id = -1, .to_id = a.id, .amount = amt };
    strncpy(tx.type, "Deposit", TYPE_LEN-1); tx.type[TYPE_LEN-1] = '\0';
    appendTransactionRecord(&tx);

    printf("Deposit successful. New balance: %.2f\n", a.balance);
}

/* Withdraw from an account with insufficient-balance check */
void withdrawMoney(void) {
    int id;
    double amt;

    printf("\nEnter account ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    printf("Enter amount to withdraw: ");
    if (scanf("%lf", &amt) != 1) { printf("Invalid amount.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    int c; while ((c = getchar()) != '\n' && c != EOF); /* flush */

    if (amt <= 0) {
        printf("Amount must be positive.\n");
        return;
    }

    Account a = findAccountByID(id);
    if (a.id == -1) {
        printf("Account not found.\n");
        return;
    }

    /* Insufficient balance check */
    if (amt > a.balance) {
        printf("\n Insufficient balance. Withdrawal canceled.\n");
        printf("Current balance: %.2f\nRequested amount: %.2f\n", a.balance, amt);
        return;
    }

    a.balance -= amt;
    updateAccountRecord(&a);

    Transaction tx = { .tx_id = nextTxID(), .from_id = a.id, .to_id = -1, .amount = amt };
    strncpy(tx.type, "Withdraw", TYPE_LEN-1); tx.type[TYPE_LEN-1] = '\0';
    appendTransactionRecord(&tx);

    printf("Withdrawal successful. Remaining balance: %.2f\n", a.balance);
}

/* Transfer between accounts with checks for existence, self-transfer and insufficient funds */
void transferMoney(void) {
    int fromID, toID;
    double amt;

    printf("\nEnter sender account ID: ");
    if (scanf("%d", &fromID) != 1) { printf("Invalid ID.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    printf("Enter receiver account ID: ");
    if (scanf("%d", &toID) != 1) { printf("Invalid ID.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    printf("Enter amount to transfer: ");
    if (scanf("%lf", &amt) != 1) { printf("Invalid amount.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    int c; while ((c = getchar()) != '\n' && c != EOF); /* flush */

    if (amt <= 0) {
        printf("Amount must be positive.\n");
        return;
    }
    if (fromID == toID) {
        printf("Cannot transfer to the same account.\n");
        return;
    }

    Account fromAcc = findAccountByID(fromID);
    Account toAcc = findAccountByID(toID);
    if (fromAcc.id == -1 || toAcc.id == -1) {
        printf("One or both accounts not found.\n");
        return;
    }

    /* Insufficient funds check */
    if (amt > fromAcc.balance) {
        printf("\n Insufficient balance in sender account. Transfer canceled.\n");
        printf("Sender balance: %.2f\nRequested amount: %.2f\n", fromAcc.balance, amt);
        return;
    }

    fromAcc.balance -= amt;
    toAcc.balance += amt;

    updateAccountRecord(&fromAcc);
    updateAccountRecord(&toAcc);

    Transaction tx = { .tx_id = nextTxID(), .from_id = fromID, .to_id = toID, .amount = amt };
    strncpy(tx.type, "Transfer", TYPE_LEN-1); tx.type[TYPE_LEN-1] = '\0';
    appendTransactionRecord(&tx);

    printf("Transfer successful.\n");
    printf("Sender new balance: %.2f\nReceiver new balance: %.2f\n", fromAcc.balance, toAcc.balance);
}

/* Show account details and transactions */
void showAccountDetails(void) {
    int id;
    printf("\nEnter account ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); int c; while ((c=getchar())!= '\n' && c!=EOF); return; }
    int c; while ((c = getchar()) != '\n' && c != EOF); /* flush */

    Account a = findAccountByID(id);
    if (a.id == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("\n--- Account ---\n");
    printf("ID: %d\nName: %s\nBalance: %.2f\n", a.id, a.name, a.balance);

    /* Print transactions where this account is sender or receiver */
    FILE *f = fopen(TX_FILE, "rb");
    if (!f) {
        printf("\nNo transactions yet.\n");
        return;
    }
    Transaction t;
    printf("\n--- Transactions ---\n");
    int found = 0;
    while (fread(&t, sizeof(Transaction), 1, f) == 1) {
        if (t.from_id == id || t.to_id == id) {
            printTransactionRow(&t);
            found = 1;
        }
    }
    if (!found) printf("No transactions for this account.\n");
    fclose(f);
}
/* ----- Internal helper implementations ----- */

/* findAccountByID: return account with id set to -1 if not found */
Account findAccountByID(int id) {
    Account notfound; notfound.id = -1;
    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) return notfound;
    Account a;
    while (fread(&a, sizeof(Account), 1, f) == 1) {
        if (a.id == id) { fclose(f); return a; }
    }
    fclose(f);
    return notfound;
}

/* nextAccountID: scan file, return max+1, start from 1 if no file */
static int nextAccountID(void) {
    FILE *f = fopen(ACC_FILE, "rb");
    if (!f) return 1;
    Account a;
    int max = 0;
    while (fread(&a, sizeof(Account), 1, f) == 1) {
        if (a.id > max) max = a.id;
    }
    fclose(f);
    return max + 1;
}

/* nextTxID: similar for transactions */
static int nextTxID(void) {
    FILE *f = fopen(TX_FILE, "rb");
    if (!f) return 1;
    Transaction t;
    int max = 0;
    while (fread(&t, sizeof(Transaction), 1, f) == 1) {
        if (t.tx_id > max) max = t.tx_id;
    }
    fclose(f);
    return max + 1;
}

/* Write a new account at end of file */
static void saveAccountRecord(const Account *acc) {
    FILE *f = fopen(ACC_FILE, "ab");
    if (!f) {
        perror("Unable to open accounts file for writing");
        return;
    }
    fwrite(acc, sizeof(Account), 1, f);
    fclose(f);
}

/* Update an account in-place: read until match then rewind and overwrite record */
static void updateAccountRecord(const Account *acc) {
    FILE *f = fopen(ACC_FILE, "r+b");
    if (!f) {
        perror("Unable to open accounts file for update");
        return;
    }
    Account tmp;
    while (fread(&tmp, sizeof(Account), 1, f) == 1) {
        if (tmp.id == acc->id) {
            fseek(f, - (long)sizeof(Account), SEEK_CUR);
            fwrite(acc, sizeof(Account), 1, f);
            break;
        }
    }
    fclose(f);
}

/* Append transaction record */
static void appendTransactionRecord(const Transaction *tx) {
    FILE *f = fopen(TX_FILE, "ab");
    if (!f) {
        perror("Unable to open transactions file for writing");
        return;
    }
    fwrite(tx, sizeof(Transaction), 1, f);
    fclose(f);
}

/* Print transaction in a compact row */
static void printTransactionRow(const Transaction *tx) {
    printf("TxID:%d %-8s From:%d To:%d Amount:%.2f\n",
           tx->tx_id, tx->type, tx->from_id, tx->to_id, tx->amount);
}

/* Delete an account: check existence, confirm, then rebuild accounts.dat */
void deleteAccount(void) {
    int id;

    printf("\nEnter account ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid ID.\n");
        int c; while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    int c; while ((c = getchar()) != '\n' && c != EOF);

    /* Check if the account exists */
    Account a = findAccountByID(id);
    if (a.id == -1) {
        printf("Account not found.\n");
        return;
    }

    printf("\nAccount Found:\n");
    printf("ID: %d\nName: %s\nBalance: %.2f\n", a.id, a.name, a.balance);

    printf("\nAre you sure you want to delete this account? (1 = Yes, 0 = No): ");
    int confirm;
    if (scanf("%d", &confirm) != 1) {
        printf("Invalid input.\n");
        int d; while ((d = getchar()) != '\n' && d != EOF);
        return;
    }
    int d; while ((d = getchar()) != '\n' && d != EOF);

    if (confirm != 1) {
        printf("Account deletion cancelled.\n");
        return;
    }

    FILE *fin = fopen(ACC_FILE, "rb");
    if (!fin) {
        printf("Error opening accounts file.\n");
        return;
    }

    FILE *fout = fopen("temp.dat", "wb");
    if (!fout) {
        fclose(fin);
        printf("Error creating temporary file.\n");
        return;
    }

    Account temp;
    int found = 0;

    /* Copy all accounts except the one being deleted */
    while (fread(&temp, sizeof(Account), 1, fin) == 1) {
        if (temp.id != id) {
            fwrite(&temp, sizeof(Account), 1, fout);
        } else {
            found = 1;
        }
    }

    fclose(fin);
    fclose(fout);

    if (!found) {
        remove("temp.dat");
        printf("Account not found during file rewrite.\n");
        return;
    }

    /* Replace accounts.dat with filtered content */
    remove(ACC_FILE);
    rename("temp.dat", ACC_FILE);

    printf("\nAccount deleted successfully.\n");
}
