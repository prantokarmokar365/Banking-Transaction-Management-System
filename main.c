#include <stdio.h>
#include <stdlib.h>
#include "bank.h"

/* Function prototypes for menus */
void loginMenu(void);
void customerMenu(void);
void managerMenu(void);
void adminMenu(void);

int main(void) {
    loginMenu();
    return 0;
}

/* ---------------- LOGIN MENU ---------------- */
void loginMenu(void) {
    int choice;

    while (1) {
        printf("\n=========== LOGIN MENU ===========\n");
        printf("1. Customer\n");
        printf("2. Manager\n");
        printf("3. Admin\n");
        printf("0. Exit\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input.\n");
            continue;
        }

        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1: customerMenu(); break;
            case 2: managerMenu(); break;
            case 3: adminMenu(); break;
            case 0:
                printf("Exiting program.\n");
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}

/* ---------------- CUSTOMER MENU ---------------- */
void customerMenu(void) {
    int choice;

    while (1) {
        printf("\n=========== CUSTOMER MENU ===========\n");
        printf("1. Log in (View single account)\n");
        printf("2. Create Account\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Transfer Money\n");
        printf("6. View Transactions of an Account\n");
        printf("0. Back to Login Menu\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input.\n");
            continue;
        }

        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1: showAccountDetails(); break;
            case 2: createAccount(); break;
            case 3: depositMoney(); break;
            case 4: withdrawMoney(); break;
            case 5: transferMoney(); break;
            case 6: showAccountDetails(); break;
            case 0: return;
            default: printf("Invalid choice.\n");
        }
    }
}

/* ---------------- MANAGER MENU ---------------- */
void managerMenu(void) {
    int choice;

    while (1) {
        printf("\n=========== MANAGER MENU ===========\n");
        printf("1. View All Accounts\n");
        printf("2. View Transactions\n");
        printf("3. Create Account\n");
        printf("4. Update Profile (Name)\n");
        printf("5. Delete Account\n");
        printf("6. Deposit Money\n");
        printf("7. Withdraw Money\n");
        printf("8. Transfer Money\n");
        printf("0. Back to Login Menu\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input.\n");
            continue;
        }

        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1: showAllAccounts(); break;
            case 2: showAccountDetails(); break;
            case 3: createAccount(); break;
            case 4: updateProfile(); break;
            case 5: deleteAccount(); break;
            case 6: depositMoney(); break;
            case 7: withdrawMoney(); break;
            case 8: transferMoney(); break;
            case 0: return;
            default: printf("Invalid choice.\n");
        }
    }
}

/* ---------------- ADMIN MENU ---------------- */
void adminMenu(void) {
    int choice;

    while (1) {
        printf("\n=========== ADMIN MENU ===========\n");
        printf("1. Role Management (Placeholder)\n");
        printf("2. System Monitoring (Placeholder)\n");
        printf("3. Backup/Restore (Placeholder)\n");
        printf("4. View All Accounts\n");
        printf("0. Back to Login Menu\n");
        printf("Choose: ");

        if (scanf("%d", &choice) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input.\n");
            continue;
        }

        int c; while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
            case 1:
                printf("Role management not implemented.\n");
                break;
            case 2:
                printf("System monitoring not implemented.\n");
                break;
            case 3:
                printf("Backup/restore not implemented.\n");
                break;
            case 4:
                showAllAccounts();
                break;
            case 0:
                return;
            default:
                printf("Invalid choice.\n");
        }
    }
}
