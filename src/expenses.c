#include "tracker.h"

/* =========================================================================
 * Module 2: Expense Management & File Persistence
 * ========================================================================= */

const char *CATEGORY_NAMES[NUM_CATEGORIES] = {
    "Food & Drinks",
    "Transport",
    "Study & Books",
    "Hostel & Bills",
    "Entertainment",
    "Others"
};

const char *getCategoryName(int categoryIndex) {
    if (categoryIndex < 0 || categoryIndex >= NUM_CATEGORIES) {
        return "Unknown";
    }
    return CATEGORY_NAMES[categoryIndex];
}

int loadExpenses(Expense expenses[], int *count, int *nextId) {
    /* TODO: Read existing records from EXPENSES_FILE (CSV),
     * populate expenses[], update *count and *nextId.
     * Return 1 if loaded, 0 if file does not exist yet.
     */
    (void)expenses;
    *count = 0;
    *nextId = 1;
    return 0;
}

int saveExpenses(const Expense expenses[], int count) {
    if (expenses == NULL || count < 0) {
        return 0;
    }

    FILE* fp = fopen(EXPENSES_FILE, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "ID,Date,Category,Description,Amount\n");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%s,%.2f\n",
                expenses[i].id,
                expenses[i].date,
                getCategoryName(expenses[i].category),
                expenses[i].description,
                expenses[i].amount);
    }
    fclose(fp);
    return 1;
}

void addExpense(Expense expenses[], int *count, int *nextId) {
    Expense item;
    
    if (expenses == NULL || count == NULL || nextId == NULL) {
        return;
    }
    if (*count >= MAX_EXPENSES) {
        printError("Max expences reached. You can no longer add any expences");
        return;
    }

    item.id = *nextId;
    getCurrentDate(item.date, sizeof(item.date));

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("%d. %s\n", i + 1, CATEGORY_NAMES[i]);
    }

    item.category = getSafeInt("\nPick a category (1-6) (type 0 to cancel): ", 0, NUM_CATEGORIES) - 1;

    if (item.category != -1) {
        while (1) {
            getSafeString("Enter description: ", item.description, sizeof(item.description));
            if (strchr(item.description, ',') != NULL) {
                printError("Description cannot contain commas (,). Please try again.\n");
                continue;
            }
            break;
        }
        item.amount = getSafeDouble("Enter amount (RM): ", 0.01, 9999.99);
    }
    else {
        printf("Action canceled.\n");
        return;
    }

    expenses[*count] = item;
    (*count)++;
    (*nextId)++;

    if (saveExpenses(expenses, *count)) {
        printf("Expense #%d added and saved!\n", item.id);
    }
    else {
        printError("Expense added, but failed to save to file.\n");
    }
    return;
}

void viewExpenses(const Expense expenses[], int count) {
    if (expenses == NULL || count <= 0) {
        printError("No expenses recorded yet.\n");
        return;
    }

    printf("\n%-4s %-12s %-16s %-25s %10s\n", "ID", "Date", "Category", "Description", "Amount");
    printf("-----------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-4d %-12s %-16s %-25s RM %7.2f\n",
                expenses[i].id,
                expenses[i].date,
                getCategoryName(expenses[i].category),
                expenses[i].description,
                expenses[i].amount);
    }
    printf("-----------------------------------------------------------------------\n");
}

static int findExpenseById(const Expense expenses[], int count, int targetId) {
    for (int i = 0; i < count; i++) {
        if (expenses[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

void editExpense(Expense expenses[], int count) {
    int id, idx, catChoice;
    char inputDesc[MAX_DESC_LEN];
    double newAmount;

    if (expenses == NULL || count <= 0) {
        printError("No expenses to edit yet.\n");
        return;
    }

    viewExpenses(expenses, count);
    
    while (1) {
        id = getSafeInt("\nEnter expenses ID to edit (0 to cancel): ", 0, MAX_EXPENSES);
        if (id == 0) {
            printf("Action canceled.\n");
            return;
        }
        idx = findExpenseById(expenses, count, id);
        if (idx == -1) {
            printError("Expense id not found.\n");
            continue;
        }
        break;
    }

    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("%d. %s\n", i + 1, CATEGORY_NAMES[i]);
    }

    catChoice = getSafeInt("Enter new category (1-6) (0 to skip): ", 0, NUM_CATEGORIES) - 1;
    if (catChoice != -1) {
        expenses[idx].category = catChoice;
    }
    while (1) {
        getSafeString("Enter new description (0 to skip): ", inputDesc, sizeof(inputDesc));
        if (strcmp(inputDesc, "0") == 0) {
            break;
        }
        if (strchr(inputDesc, ',') != NULL) {
            printError("Description cannot contain commas (,). Please try again.\n");
            continue;
        }
        strcpy(expenses[idx].description, inputDesc);
        break;
    }
    while (1) {
        newAmount = getSafeDouble("Enter new Amount (RM) (0 to skip): ", 0.00, 9999.99);
        if (newAmount == 0.0) {
            break;
        }
        else if (newAmount < 0.01) {
            printf("Amount must be at least RM0.01.\n");
            continue;
        }
        expenses[idx].amount = newAmount;
        break;
    }
    getCurrentDate(expenses[idx].date, sizeof(expenses[idx].date));
    
    if (saveExpenses(expenses, count)) {
        printf("Expenses upddated and saved succesfully.");
    }
    else {
        printError("Expenses updateed, but not saved to file.");
    }
}

void deleteExpense(Expense expenses[], int *count) {
    int id, idx;

    viewExpenses(expenses, *count);

    if (expenses == NULL || *count <= 0) {
        printError("No expenses to delete yet.\n");
        return;
    }

    while (1) {
        id = getSafeInt("\nEnter expenses ID to delete (0 to cancel): ", 0, MAX_EXPENSES);
        if (id == 0) {
            printf("Action canceled.\n");
            return;
        }
        idx = findExpenseById(expenses, *count, id);
        if (idx == -1) {
            printError("Expense id not found.\n");
            continue;
        }
        break;
    }

    for (int i = idx; i < *count - 1; i++) {
        expenses[i] = expenses[i + 1];
        expenses[i].id = i + 1;
    }
    (*count)--;

    if (saveExpenses(expenses, *count)) {
        printf("Expenses deleted and saved succesfully.\n");
    }
    else {
        printf("Expenses deleted, but not saved to file.");
    }
}
