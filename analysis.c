#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 500

struct Transaction {
    int id;
    char title[50];
    char category[30];
    float amount;
    char type[15];
};

struct Transaction transactions[MAX];
int count = 0;

// Save transactions to file
void saveData() {
    FILE *fp = fopen("expenses.dat", "wb");

    if (fp == NULL) {
        printf("\nError saving data!\n");
        return;
    }

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(transactions, sizeof(struct Transaction), count, fp);

    fclose(fp);
}

// Load transactions from file
void loadData() {
    FILE *fp = fopen("expenses.dat", "rb");

    if (fp == NULL)
        return;

    fread(&count, sizeof(int), 1, fp);

    if (count < 0 || count > MAX) {
        count = 0;
        fclose(fp);
        return;
    }

    fread(transactions, sizeof(struct Transaction),
          count, fp);

    fclose(fp);
}

// Add transaction
void addTransaction() {
    if (count >= MAX) {
        printf("\nTransaction limit reached!\n");
        return;
    }

    struct Transaction t;

    t.id = count + 1;

    printf("\nEnter transaction title: ");
    scanf(" %49[^\n]", t.title);

    printf("Enter category: ");
    scanf(" %29[^\n]", t.category);

    printf("Enter amount: ");
    if (scanf("%f", &t.amount) != 1 || t.amount <= 0) {
        printf("Invalid amount!\n");
        while (getchar() != '\n');
        return;
    }

    int choice;

    printf("\n1. Income");
    printf("\n2. Expense");
    printf("\nChoose type: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid choice!\n");
        while (getchar() != '\n');
        return;
    }

    if (choice == 1)
        strcpy(t.type, "Income");
    else if (choice == 2)
        strcpy(t.type, "Expense");
    else {
        printf("Invalid transaction type!\n");
        return;
    }

    transactions[count] = t;
    count++;

    saveData();

    printf("\nTransaction added successfully!\n");
}

// View transactions
void viewTransactions() {
    if (count == 0) {
        printf("\nNo transactions found!\n");
        return;
    }

    printf("\n========== TRANSACTION HISTORY ==========\n");

    printf("%-5s %-20s %-15s %-12s %-10s\n",
           "ID", "Title", "Category", "Amount", "Type");

    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-15s Rs.%-8.2f %-10s\n",
               transactions[i].id,
               transactions[i].title,
               transactions[i].category,
               transactions[i].amount,
               transactions[i].type);
    }
}

// Calculate balance
void showBalance() {
    float income = 0, expense = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(transactions[i].type, "Income") == 0)
            income += transactions[i].amount;
        else
            expense += transactions[i].amount;
    }

    printf("\n========== FINANCIAL SUMMARY ==========\n");

    printf("Total Income   : Rs. %.2f\n", income);
    printf("Total Expenses : Rs. %.2f\n", expense);
    printf("Current Balance: Rs. %.2f\n",
           income - expense);
}

// Delete transaction
void deleteTransaction() {
    int id, found = 0;

    printf("\nEnter transaction ID to delete: ");

    if (scanf("%d", &id) != 1) {
        printf("Invalid ID!\n");
        while (getchar() != '\n');
        return;
    }

    for (int i = 0; i < count; i++) {
        if (transactions[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                transactions[j] = transactions[j + 1];
            }

            count--;
            found = 1;
            break;
        }
    }

    if (found) {
        saveData();
        printf("\nTransaction deleted successfully!\n");
    } else {
        printf("\nTransaction ID not found!\n");
    }
}

// Main menu
int main() {
    int choice;

    loadData();

    printf("\n====================================");
    printf("\n       PERSONAL EXPENSE TRACKER");
    printf("\n====================================");

    do {
        printf("\n\n============= MAIN MENU =============");
        printf("\n1. Add Income / Expense");
        printf("\n2. View All Transactions");
        printf("\n3. View Financial Summary");
        printf("\n4. Delete Transaction");
        printf("\n5. Exit");
        printf("\n=====================================");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addTransaction();
                break;

            case 2:
                viewTransactions();
                break;

            case 3:
                showBalance();
                break;

            case 4:
                deleteTransaction();
                break;

            case 5:
                saveData();
                printf("\nThank you for using Expense Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);

    return 0;
}
