#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int simpleHash(char password[]) {
    int hash = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        hash += password[i];
    }
    return hash;
}

int main() {
    FILE *file;
    char username[50], password[50];
    char phone[20], accountNumber[20];
    char users[20][50], accounts[20][20];
    int hashes[20], balances[20];
    int count = 0;
    int choice, amount;

    /* Make sure user.txt exists */
    file = fopen("user.txt", "a"); // create file if missing
    if (file == NULL) {
        printf("Cannot create data file.\n");
        return 0;
    }
    fclose(file);

    while (1) {
        printf("\n=== F3DS BANK ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        /* REGISTER */
        if (choice == 1) {
            printf("Enter Username: ");
            scanf("%s", username);
            printf("Enter Password: ");
            scanf("%s", password);
            printf("Enter Phone Number (e.g. 08012345678): ");
            scanf("%s", phone);

            /* Remove first zero for account number */
            if (phone[0] == '0') {
                strcpy(accountNumber, phone + 1);
            } else {
                strcpy(accountNumber, phone);
            }

            /* Append new account to file */
            file = fopen("user.txt", "a");
            fprintf(file, "%s %d %d %s\n", username, simpleHash(password), 1000, accountNumber);
            fclose(file);

            printf("Account created successfully! Your account number is: %s\n", accountNumber);
        }

        /* LOGIN */
        else if (choice == 2) {
            /* Load all users */
            file = fopen("user.txt", "r");
            count = 0;
            while (fscanf(file, "%s %d %d %s", users[count], &hashes[count], &balances[count], accounts[count]) != EOF) {
                count++;
            }
            fclose(file);

            if (count == 0) {
                printf("No accounts found. Please register first.\n");
                continue;
            }

            int currentUser = -1;
            int attempts = 0;
            while (currentUser == -1 && attempts < 5) { // max 5 attempts
                printf("Enter Username: ");
                scanf("%s", username);
                printf("Enter Password: ");
                scanf("%s", password);

                for (int i = 0; i < count; i++) {
                    if (strcmp(username, users[i]) == 0 &&
                        simpleHash(password) == hashes[i]) {
                        currentUser = i;
                        break;
                    }
                }

                if (currentUser == -1) {
                    printf("Wrong username or password\n");
                    attempts++;
                }
            }

            if (currentUser == -1) {
                printf("Too many failed login attempts. Returning to main menu.\n");
                continue;
            }

            printf("Login successful! Your account number is: %s\n", accounts[currentUser]);

            /* ATM MENU */
            while (1) {
                printf("\n1. Check Balance\n");
                printf("2. Transfer Money\n");
                printf("3. Deposit Money\n");
                printf("4. Logout\n");
                printf("Choose an option: ");
                scanf("%d", &choice);

                if (choice == 1) {
                    printf("Balance: %d\n", balances[currentUser]);
                }

                else if (choice == 2) {
                    char targetAccount[20];
                    int rec = -1;

                    printf("Enter receiver account number: ");
                    scanf("%s", targetAccount);
                    printf("Enter amount: ");
                    scanf("%d", &amount);

                    for (int i = 0; i < count; i++) {
                        if (strcmp(targetAccount, accounts[i]) == 0) {
                            rec = i;
                            break;
                        }
                    }

                    if (rec == -1) {
                        printf("Account not found\n");
                    }
                    else if (amount <= 0 || balances[currentUser] < amount) {
                        printf("Invalid amount\n");
                    }
                    else {
                        balances[currentUser] -= amount;
                        balances[rec] += amount;
                        printf("Transfer successful! New balance: %d\n", balances[currentUser]);
                    }
                }

                else if (choice == 3) {
                    printf("Enter amount: ");
                    scanf("%d", &amount);
                    if (amount > 0) {
                        balances[currentUser] += amount;
                        printf("Deposit successful! New balance: %d\n", balances[currentUser]);
                    } else {
                        printf("Invalid amount\n");
                    }
                }

                else if (choice == 4) {
                    /* Save all accounts before logout */
                    file = fopen("user.txt", "w");
                    for (int i = 0; i < count; i++) {
                        fprintf(file, "%s %d %d %s\n", users[i], hashes[i], balances[i], accounts[i]);
                    }
                    fclose(file);
                    printf("Logged out\n");
                    break;
                }

                else {
                    printf("Invalid option\n");
                }
            }
        }

        else if (choice == 3) {
            printf("Exiting... Goodbye!\n");
            break;
        }

        else {
            printf("Invalid option\n");
        }
    }

    return 0;
}
