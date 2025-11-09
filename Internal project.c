#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "accounts.txt"

// Structure for Bank Account
typedef struct {
    int accountNumber;
    char name[50];
    float balance;
} BankAccount;

// Function to create a new bank account
void createAccount() {
    BankAccount newAccount;
    printf("Enter Account Number: ");
    scanf("%d", &newAccount.accountNumber);
    printf("Enter Name: ");
    scanf("%s", newAccount.name);
    printf("Enter Initial Balance: ");
    scanf("%f", &newAccount.balance);

    FILE *file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    fprintf(file, "%d %s %.2f\n", newAccount.accountNumber, newAccount.name, newAccount.balance);
    fclose(file);
    printf("Account created successfully.\n");
}

// Function to deposit money into an account
void deposit() {
    int accountNumber;
    float amount;
    printf("Enter Account Number: ");
    scanf("%d", &accountNumber);
    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    FILE *file = fopen(FILE_NAME, "r");
    FILE *tempFile = fopen("temp.txt", "w");
    if (file == NULL || tempFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    BankAccount account;
    int found = 0;
    while (fscanf(file, "%d %s %f\n", &account.accountNumber, account.name, &account.balance) != EOF) {
        if (account.accountNumber == accountNumber) {
            account.balance += amount;
            found = 1;
        }
        fprintf(tempFile, "%d %s %.2f\n", account.accountNumber, account.name, account.balance);
    }

    fclose(file);
    fclose(tempFile);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found) {
        printf("Deposit successful.\n");
    } else {
        printf("Account not found.\n");
    }
}

// Function to withdraw money from an account
void withdraw() {
    int accountNumber;
    float amount;
    printf("Enter Account Number: ");
    scanf("%d", &accountNumber);
    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    FILE *file = fopen(FILE_NAME, "r");
    FILE *tempFile = fopen("temp.txt", "w");
    if (file == NULL || tempFile == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    BankAccount account;
    int found = 0;
    while (fscanf(file, "%d %s %f\n", &account.accountNumber, account.name, &account.balance) != EOF) {
        if (account.accountNumber == accountNumber) {
            if (account.balance >= amount) {
                account.balance -= amount;
                found = 1;
            } else {
                printf("Insufficient balance.\n");
                found = 2;
            }
        }
        fprintf(tempFile, "%d %s %.2f\n", account.accountNumber, account.name, account.balance);
    }

    fclose(file);
    fclose(tempFile);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found == 1) {
        printf("Withdrawal successful.\n");
    } else if (found == 0) {
        printf("Account not found.\n");
    }
}

// Function to check account balance
void checkBalance() {
    int accountNumber;
    printf("Enter Account Number: ");
    scanf("%d", &accountNumber);

    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    BankAccount account;
    int found = 0;
    while (fscanf(file, "%d %s %f\n", &account.accountNumber, account.name, &account.balance) != EOF) {
        if (account.accountNumber == accountNumber) {
            printf("Account Balance: %.2f\n", account.balance);
            found = 1;
            break;
        }
    }

    fclose(file);
    if (!found) {
        printf("Account not found.\n");
    }
}

int main() {
    int choice;
    while (1) {
        printf("Banking System Menu:\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Check Balance\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Please choose a valid option.\n");
        }
    }
    return 0;
}
