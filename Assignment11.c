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
    char users[20][50];
    int hashes[20], balances[20];
    int count = 0;
    int choice, amount;

    printf("Welcome to F3DS BANK\n");
    printf("1. Register\n");
    printf("2. Login\n");
    scanf("%d", &choice);

    /* REGISTER */
    if (choice == 1) {
        printf("Enter Username: ");
        scanf("%s", username);
        printf("Enter Password: ");
        scanf("%s", password);

        file = fopen("user.txt", "a");
        if (file == NULL) {
            printf("File error\n");
            return 0;
        }

        fprintf(file, "%s %d %d\n", username, simpleHash(password), 1000);
        fclose(file);

        printf("Account created successfully. Restart program to login.\n");
        return 0;
    }

    /* LOAD USERS */
    file = fopen("user.txt", "r");
    if (file == NULL) {
        printf("No accounts found. Please register first.\n");
        return 0;
    }

    while (fscanf(file, "%s %d %d", users[count], &hashes[count], &balances[count]) != EOF) {
        count++;
    }
    fclose(file);

    /* LOGIN */
    int currentUser = -1;
    while (currentUser == -1) {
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
        }
    }

    printf("Login successful!\n");

    /* ATM MENU */
    while (1) {
        printf("\n1. Check Balance\n");
        printf("2. Transfer Money\n");
        printf("3. Deposit Money\n");
        printf("4. Logout\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Balance: %d\n", balances[currentUser]);
        }

        else if (choice == 2) {
            char receiver[50];
            int rec = -1;

            printf("Enter receiver username: ");
            scanf("%s", receiver);
            printf("Enter amount: ");
            scanf("%d", &amount);

            for (int i = 0; i < count; i++) {
                if (strcmp(receiver, users[i]) == 0) {
                    rec = i;
                    break;
                }
            }

            if (rec == -1) {
                printf("Receiver not found\n");
            }
            else if (amount <= 0 || balances[currentUser] < amount) {
                printf("Invalid amount\n");
            }
            else {
                balances[currentUser] -= amount;
                balances[rec] += amount;
                printf("Transfer successful\n");
            }
        }

        else if (choice == 3) {
            printf("Enter amount: ");
            scanf("%d", &amount);
            if (amount > 0) {
                balances[currentUser] += amount;
                printf("Deposit successful\n");
            }
        }

        else if (choice == 4) {
            file = fopen("user.txt", "w");
            for (int i = 0; i < count; i++) {
                fprintf(file, "%s %d %d\n", users[i], hashes[i], balances[i]);
            }
            fclose(file);
            printf("Logged out\n");
            break;
        }
    }

    return 0;
}
