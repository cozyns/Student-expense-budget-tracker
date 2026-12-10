#include "tracker.h"

/* =========================================================================
 * Module 3: Analytics, Alerts & Organization
 * ========================================================================= */

double calculateTotalSpending(const Expense expenses[], int count) {
    double total = 0.0;
    for (int i = 0; i < count; i++) {
        total += expenses[i].amount;
    }
    return total;
}

void showBudgetDashboard(const UserProfile *profile, const Expense expenses[], int count) {
    /* TODO: Compute total spending, average transaction, highest expense,
     * percentage of profile->monthlyBudget used, and print color-coded status:
     *   < 80%    -> SAFE (COLOR_GREEN)
     *   80-99%   -> WARNING (COLOR_YELLOW)
     *   >= 100%  -> CRITICAL (COLOR_RED)
     */
    (void)profile;
    (void)expenses;
    (void)count;
    printf("[TODO - Module 3] showBudgetDashboard() not yet implemented.\n");
}

void showCategoryBarChart(const Expense expenses[], int count) {
    /* TODO: Sum spending across the 6 categories and render an ASCII bar chart. */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 3] showCategoryBarChart() not yet implemented.\n");
}

void searchExpenses(const Expense expenses[], int count) {
    /* TODO: Search expenses by keyword (description) or category. */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 3] searchExpenses() not yet implemented.\n");
}

void sortExpensesMenu(Expense expenses[], int count) {
    /* TODO: Implement Bubble Sort options (e.g., by amount ascending/descending
     * or by date) and display sorted list.
     */
    (void)expenses;
    (void)count;
    printf("[TODO - Module 3] sortExpensesMenu() not yet implemented.\n");
}
