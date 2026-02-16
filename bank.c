#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store  data
typedef struct {
    char firstName[30];
    char lastName[30];
    char username[30];
    char password[30];
    float balance;
} Account;

// Function prototypes
void createAccount();
void login();
void depositMoney(char username[]);
void withdrawMoney(char username[]);
void transferMoney(char username[]);
void checkBalance(char username[]);
void viewTransactionHistory(char username[]);
void addTransaction(char username[], char type[], float amount);

// Main Function
int main() {
    int choice;

    while (1) {
        printf("\n===== WELCOME TO BANK MANAGEMENT SYSTEM =====\n");
        printf("1. CREATE A BANK ACCOUNT\n");
        printf("2. LOGIN\n");
        printf("3. EXIT\n");
        printf("ENTER YOUR CHOICE: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                login();
                break;
            case 3:
                printf("Thank you for using our banking system!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Create Account
void createAccount() {
    Account acc;

    printf("\nEnter First Name: ");
    scanf("%s", acc.firstName);

    printf("Enter Last Name: ");
    scanf("%s", acc.lastName);

    printf("Create Username: ");
    scanf("%s", acc.username);

    FILE *check = fopen(acc.username, "rb");
    if (check != NULL) {
        printf("Username already exists!\n");
        fclose(check);
        return;
    }

    printf("Create Password: ");
    scanf("%s", acc.password);

    acc.balance = 0.0;

    FILE *file = fopen(acc.username, "wb");
    if (file == NULL) {
        printf("Error creating account!\n");
        return;
    }

    fwrite(&acc, sizeof(Account), 1, file);
    fclose(file);

    printf("Account successfully created!\n");
}

// Login
void login() {
    char username[30], password[30];
    Account acc;

    printf("\nEnter Username: ");
    scanf("%s", username);

    printf("Enter Password: ");
    scanf("%s", password);

    FILE *file = fopen(username, "rb");
    if (file == NULL) {
        printf("Account not found!\n");
        return;
    }

    fread(&acc, sizeof(Account), 1, file);
    fclose(file);

    if (strcmp(acc.password, password) == 0) {
        printf("\nLogin Successful!\n");

        int choice;
        while (1) {
            printf("\n1. Deposit Money\n");
            printf("2. Withdraw Money\n");
            printf("3. Transfer Money\n");
            printf("4. Check Balance\n");
            printf("5. View Transaction History\n");
            printf("6. Logout\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    depositMoney(username);
                    break;
                case 2:
                    withdrawMoney(username);
                    break;
                case 3:
                    transferMoney(username);
                    break;
                case 4:
                    checkBalance(username);
                    break;
                case 5:
                    viewTransactionHistory(username);
                    break;
                case 6:
                    printf("Logged out successfully!\n");
                    return;
                default:
                    printf("Invalid choice!\n");
            }
        }
    } else {
        printf("Incorrect password!\n");
    }
}

// Add Transaction
void addTransaction(char username[], char type[], float amount) {
    char filename[50];
    sprintf(filename, "%s_history.txt", username);

    FILE *file = fopen(filename, "a");
    if (file == NULL) return;

    fprintf(file, "%s : %.2f\n", type, amount);
    fclose(file);
}

// View Transaction History
void viewTransactionHistory(char username[]) {
    char filename[50], ch;
    sprintf(filename, "%s_history.txt", username);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No transactions found.\n");
        return;
    }

    printf("\n---- Transaction History ----\n");
    while ((ch = fgetc(file)) != EOF) {
        printf("%c", ch);
    }
    fclose(file);
    printf("\n-----------------------------\n");
}

// Deposit
void depositMoney(char username[]) {
    Account acc;
    float amount;

    FILE *file = fopen(username, "rb");
    fread(&acc, sizeof(Account), 1, file);
    fclose(file);

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("Invalid amount!\n");
        return;
    }

    acc.balance += amount;

    file = fopen(username, "wb");
    fwrite(&acc, sizeof(Account), 1, file);
    fclose(file);

    addTransaction(username, "Deposited", amount);

    printf("Deposit successful! New balance: %.2f\n", acc.balance);
}

// Withdraw
void withdrawMoney(char username[]) {
    Account acc;
    float amount;

    FILE *file = fopen(username, "rb");
    fread(&acc, sizeof(Account), 1, file);
    fclose(file);

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount > acc.balance) {
        printf("Invalid or insufficient balance!\n");
        return;
    }

    acc.balance -= amount;

    file = fopen(username, "wb");
    fwrite(&acc, sizeof(Account), 1, file);
    fclose(file);

    addTransaction(username, "Withdrawn", amount);

    printf("Withdrawal successful! New balance: %.2f\n", acc.balance);
}

// Transfer
void transferMoney(char username[]) {
    Account sender, receiver;
    char recipient[30];
    float amount;

    FILE *file = fopen(username, "rb");
    fread(&sender, sizeof(Account), 1, file);
    fclose(file);

    printf("Enter recipient username: ");
    scanf("%s", recipient);

    printf("Enter amount to transfer: ");
    scanf("%f", &amount);

    if (amount <= 0 || amount > sender.balance) {
        printf("Invalid or insufficient balance!\n");
        return;
    }

    file = fopen(recipient, "rb");
    if (file == NULL) {
        printf("Recipient account not found!\n");
        return;
    }

    fread(&receiver, sizeof(Account), 1, file);
    fclose(file);

    sender.balance -= amount;
    receiver.balance += amount;

    file = fopen(username, "wb");
    fwrite(&sender, sizeof(Account), 1, file);
    fclose(file);

    file = fopen(recipient, "wb");
    fwrite(&receiver, sizeof(Account), 1, file);
    fclose(file);

    addTransaction(username, "Transferred", amount);
    addTransaction(recipient, "Received", amount);

    printf("Transfer successful!\n");
}

// Check Balance
void checkBalance(char username[]) {
    Account acc;

    FILE *file = fopen(username, "rb");
    fread(&acc, sizeof(Account), 1, file);
    fclose(file);

    printf("Your current balance is: %.2f\n", acc.balance);
}