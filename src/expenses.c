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
    /* TODO: Write CSV header and all expense rows to EXPENSES_FILE.
     * Format: ID,Date,Category,Description,Amount
     * Return 1 on success, 0 on failure.
     */
    (void)expenses;
    (void)count;
    return 0;
}

void addExpense(Expense expenses[], int *count, int *nextId) {
    /* TODO: Check *count < MAX_EXPENSES, get category/description/amount,
     * auto-stamp date with getCurrentDate(), increment *count and *nextId,
     * and call saveExpenses().
     */
    (void)expenses;
    (void)count;
    (void)nextId;
    printf("[TODO - Module 2] addExpense() not yet implemented.\n");
}

void viewExpenses(const Expense expenses[], int count) {
    /* TODO: Display formatted table of all recorded expenses. */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 2] viewExpenses() not yet implemented.\n");
}

void editExpense(Expense expenses[], int count) {
    /* TODO: Find expense by ID, update fields, and call saveExpenses(). */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 2] editExpense() not yet implemented.\n");
}

void deleteExpense(Expense expenses[], int *count) {
    /* TODO: Find expense by ID, shift remaining elements left,
     * decrement *count, and call saveExpenses().
     */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 2] deleteExpense() not yet implemented.\n");
}
