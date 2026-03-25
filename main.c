#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

// 🧾 Get current time
void getTime(char *buffer) {
    time_t t;
    time(&t);
    strcpy(buffer, ctime(&t));
}

// 🧾 Log transaction
void logTransaction(int accNo, char type[], float amount) {
    FILE *fp = fopen("transactions.txt", "a");
    char timeStr[50];
    getTime(timeStr);

    fprintf(fp, "%d %s %.2f %s", accNo, type, amount, timeStr);
    fclose(fp);
}

// 🆕 Create account
void createAccount() {
    FILE *fp = fopen("accounts.txt", "a");
    struct Account a;

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);
    printf("Enter Name: ");
    scanf("%s", a.name);
    printf("Enter Balance: ");
    scanf("%f", &a.balance);

    fprintf(fp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
    fclose(fp);

    printf("Account Created!\n");
}

// 🔍 Search account
int searchAccount(int accNo, struct Account *a) {
    FILE *fp = fopen("accounts.txt", "r");

    while (fscanf(fp, "%d %s %f", &a->accNo, a->name, &a->balance) != EOF) {
        if (a->accNo == accNo) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// 💾 Update account
void updateAccount(struct Account updated) {
    FILE *fp = fopen("accounts.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    struct Account a;

    while (fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF) {
        if (a.accNo == updated.accNo)
            fprintf(temp, "%d %s %.2f\n", updated.accNo, updated.name, updated.balance);
        else
            fprintf(temp, "%d %s %.2f\n", a.accNo, a.name, a.balance);
    }

    fclose(fp);
    fclose(temp);

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");
}

// 💰 Deposit
void deposit() {
    int accNo;
    float amount;
    struct Account a;

    printf("Enter AccNo: ");
    scanf("%d", &accNo);

    if (searchAccount(accNo, &a)) {
        printf("Enter amount: ");
        scanf("%f", &amount);

        a.balance += amount;
        updateAccount(a);
        logTransaction(accNo, "DEPOSIT", amount);

        printf("Deposit Successful!\n");
    } else {
        printf("Account not found!\n");
    }
}

// 💸 Withdraw
void withdraw() {
    int accNo;
    float amount;
    struct Account a;

    printf("Enter AccNo: ");
    scanf("%d", &accNo);

    if (searchAccount(accNo, &a)) {
        printf("Enter amount: ");
        scanf("%f", &amount);

        if (a.balance >= amount) {
            a.balance -= amount;
            updateAccount(a);
            logTransaction(accNo, "WITHDRAW", amount);
            printf("Withdrawal Successful!\n");
        } else {
            printf("Insufficient Balance!\n");
        }
    } else {
        printf("Account not found!\n");
    }
}

// 📊 Display all accounts
void displayAccounts() {
    FILE *fp = fopen("accounts.txt", "r");
    struct Account a;

    printf("\n--- Accounts ---\n");

    while (fscanf(fp, "%d %s %f", &a.accNo, a.name, &a.balance) != EOF) {
        printf("AccNo: %d Name: %s Balance: %.2f\n", a.accNo, a.name, a.balance);
    }

    fclose(fp);
}

// 📜 Last 5 transactions
void lastTransactions(int accNo) {
    FILE *fp = fopen("transactions.txt", "r");
    char lines[100][200];
    int count = 0;

    while (fgets(lines[count], sizeof(lines[count]), fp)) {
        if (strstr(lines[count], " ") != NULL) {
            if (atoi(lines[count]) == accNo) {
                count++;
            }
        }
    }

    fclose(fp);

    printf("\n--- Last 5 Transactions ---\n");
    int start = (count > 5) ? count - 5 : 0;

    for (int i = start; i < count; i++) {
        printf("%s", lines[i]);
    }
}

// 🔍 Search and display
void searchAndDisplay() {
    int accNo;
    struct Account a;

    printf("Enter AccNo: ");
    scanf("%d", &accNo);

    if (searchAccount(accNo, &a)) {
        printf("Found: %s Balance: %.2f\n", a.name, a.balance);
    } else {
        printf("Not found!\n");
    }
}

// 🧭 Main menu
int main() {
    int choice;

    do {
        printf("\n1. Create Account\n2. Deposit\n3. Withdraw\n4. View Accounts\n5. Search\n6. Last 5 Transactions\n0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: displayAccounts(); break;
            case 5: searchAndDisplay(); break;
            case 6: {
                int accNo;
                printf("Enter AccNo: ");
                scanf("%d", &accNo);
                lastTransactions(accNo);
                break;
            }
        }

    } while (choice != 0);

    return 0;
}