#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "expenses.txt"
#define MAX_LINE 256

struct Record {
    char date[20];
    float amount;
    char type[10];      // "income" or "expense"
    char description[100];
};

/* Helper: pause (press Enter to continue) */
void pause_console() {
    printf("\nPress Enter to continue...");
    getchar(); // consume leftover newline
    getchar();
}

/* Add a record (type = "income" or "expense") */
void addRecord(const char *type) {
    struct Record r;
    FILE *fp;

    printf("\nEnter date (YYYY-MM-DD): ");
    scanf("%19s", r.date);
    printf("Enter amount: ");
    scanf("%f", &r.amount);
    getchar(); // consume newline after amount
    printf("Enter description: ");
    fgets(r.description, sizeof(r.description), stdin);
    // Remove trailing newline from description
    if (r.description[strlen(r.description)-1] == '\n')
        r.description[strlen(r.description)-1] = '\0';

    strcpy(r.type, type);

    fp = fopen(DATA_FILE, "a");
    if (fp == NULL) {
        printf("Error: Could not open data file.\n");
        return;
    }
    // Write as: date|amount|type|description\n
    fprintf(fp, "%s|%.2f|%s|%s\n", r.date, r.amount, r.type, r.description);
    fclose(fp);

    printf("\nRecord saved successfully.\n");
}

/* View all records */
void viewRecords() {
    FILE *fp;
    char line[MAX_LINE];
    int count = 0;

    fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("\nNo records found (file not present).\n");
        return;
    }

    printf("\nAll Records:\n");
    printf("------------------------------------------------------------\n");
    printf("%-12s  %-8s  %-8s  %s\n", "Date", "Amount", "Type", "Description");
    printf("------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char *token;
        char date[20], type[10], desc[100];
        float amount = 0.0;

        // Parse date
        token = strtok(line, "|");
        if (token == NULL) continue;
        strncpy(date, token, sizeof(date)); date[sizeof(date)-1] = '\0';

        // Parse amount
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        amount = atof(token);

        // Parse type
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strncpy(type, token, sizeof(type)); type[sizeof(type)-1] = '\0';

        // Parse description (rest of line)
        token = strtok(NULL, "\n"); // remaining text
        if (token == NULL) strcpy(desc, "");
        else {
            // token may still contain newline removed by strtok
            strncpy(desc, token, sizeof(desc)); desc[sizeof(desc)-1] = '\0';
        }

        printf("%-12s  %-8.2f  %-8s  %s\n", date, amount, type, desc);
        count++;
    }

    fclose(fp);

    if (count == 0) printf("No records to show.\n");
}

/* Show balance: sum(income) - sum(expense) */
void showBalance() {
    FILE *fp;
    char line[MAX_LINE];
    double income = 0.0, expense = 0.0;

    fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        printf("\nNo records found (file not present).\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        char *token;
        float amount = 0.0;
        char type[20];

        token = strtok(line, "|"); // date
        if (token == NULL) continue;

        token = strtok(NULL, "|"); // amount
        if (token == NULL) continue;
        amount = atof(token);

        token = strtok(NULL, "|"); // type
        if (token == NULL) continue;
        strncpy(type, token, sizeof(type)); type[sizeof(type)-1] = '\0';

        if (strncmp(type, "income", 6) == 0) income += amount;
        else if (strncmp(type, "expense", 7) == 0) expense += amount;
    }

    fclose(fp);

    printf("\nTotal Income:  %.2f\n", income);
    printf("Total Expense: %.2f\n", expense);
    printf("Balance:       %.2f\n", income - expense);
}

int main() {
    int choice;

    while (1) {
        printf("\n================ DAILY EXPENSE TRACKER ================\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View All Records\n");
        printf("4. Show Balance\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        if (scanf("%d", &choice) != 1) {
            // handle invalid input
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                addRecord("income");
                break;
            case 2:
                addRecord("expense");
                break;
            case 3:
                viewRecords();
                break;
            case 4:
                showBalance();
                break;
            case 5:
                printf("Exiting. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}
