#include "tracker.h"

#ifdef _WIN32
#include <windows.h>
#endif

static void printBanner(void) {
    setConsoleColor(COLOR_CYAN);
    printf("=====================================================\n");
    printf("       UniMAP STUDENT EXPENSE & BUDGET TRACKER       \n");
    printf("         Group: MAGGIE TOMYAM (IMJ11304)             \n");
    printf("=====================================================\n");
    setConsoleColor(COLOR_DEFAULT);
}

static void printMainMenu(const UserProfile *profile) {
    printf("\nLogged in as: %s | Monthly Budget: RM %.2f\n",
           profile->name, profile->monthlyBudget);
    printf("-----------------------------------------------------\n");
    printf("  1. Add Expense\n");
    printf("  2. View All Expenses\n");
    printf("  3. Edit Expense\n");
    printf("  4. Delete Expense\n");
    printf("  5. Budget Dashboard & Alerts\n");
    printf("  6. Category Spending Bar Chart\n");
    printf("  7. Search Expenses\n");
    printf("  8. Sort Expenses\n");
    printf("  9. Update Monthly Budget\n");
    printf("  0. Exit\n");
    printf("-----------------------------------------------------\n");
}

void setConsoleColor(ConsoleColor color) {
#ifdef _WIN32
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    WORD attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    switch (color) {
        case COLOR_GREEN:
            attr = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case COLOR_YELLOW:
            attr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
            break;
        case COLOR_RED:
            attr = FOREGROUND_RED | FOREGROUND_INTENSITY;
            break;
        case COLOR_CYAN:
            attr = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
            break;
        case COLOR_DEFAULT:
        default:
            break;
    }
    SetConsoleTextAttribute(hConsole, attr);
#else
    switch (color) {
        case COLOR_GREEN:   printf("\033[1;32m"); break;
        case COLOR_YELLOW:  printf("\033[1;33m"); break;
        case COLOR_RED:     printf("\033[1;31m"); break;
        case COLOR_CYAN:    printf("\033[1;36m"); break;
        case COLOR_DEFAULT:
        default:            printf("\033[0m");    break;
    }
#endif
}

static void clearScreen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void pauseScreen(void) {
    int ch;
    printf("\nPress Enter to continue...");
    ch = getchar();
    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }
}

int main(void) {
    UserProfile profile = {"Guest Student", "0000", 0.0};
    Expense expenses[MAX_EXPENSES];
    int expenseCount = 0;
    int nextId = 1;
    int choice = -1;

    printBanner();

    if (!loadUserProfile(&profile)) {
        printf("\n[Setup] No profile found. Starting first-time registration...\n");
        registerUser(&profile);
    } else {
        if (!authenticateUser(&profile)) {
            printError("\nToo many failed PIN attempts. Exiting for security.\n");
            return 1;
        }
    }

    loadExpenses(expenses, &expenseCount, &nextId);

    do {
        clearScreen();
        printBanner();

        printMainMenu(&profile);
        choice = getSafeInt("Select an option (0-9): ", 0, 9);

        clearScreen();

        switch (choice) {
            case 1:
                addExpense(expenses, &expenseCount, &nextId);
                break;
            case 2:
                viewExpenses(expenses, expenseCount);
                break;
            case 3:
                editExpense(expenses, expenseCount);
                break;
            case 4:
                deleteExpense(expenses, &expenseCount);
                break;
            case 5:
                showBudgetDashboard(&profile, expenses, expenseCount);
                break;
            case 6:
                showCategoryBarChart(expenses, expenseCount);
                break;
            case 7:
                searchExpenses(expenses, expenseCount);
                break;
            case 8:
                sortExpensesMenu(expenses, expenseCount);
                break;
            case 9:
                updateMonthlyBudget(&profile);
                break;
            case 0:
                printf("\nSaving and exiting. Goodbye!\n");
                break;
            default:
                printError("\nInvalid selection.\n");
                break;
        }

        if (choice != 0) {
            pauseScreen();
        }
    } while (choice != 0);

    return 0;
}
