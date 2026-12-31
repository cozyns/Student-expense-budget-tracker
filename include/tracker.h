#ifndef TRACKER_H
#define TRACKER_H

/* Allow standard C library functions (fopen, strcpy, localtime, etc.) on MSVC */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* =========================================================================
 * System Limits & File Paths
 * ========================================================================= */
#define MAX_EXPENSES        500
#define MAX_NAME_LEN        64
#define MAX_DESC_LEN        100
#define PIN_LEN             5       /* 4 digits + null terminator */
#define DATE_LEN            11      /* YYYY-MM-DD + null terminator */
#define NUM_CATEGORIES      6
#define MAX_PIN_ATTEMPTS    3

#define PROFILE_FILE        "data/user_profile.txt"
#define EXPENSES_FILE       "data/expenses.csv"

#define ALERT_WARNING_PCT   80.0
#define ALERT_CRITICAL_PCT  100.0

/* =========================================================================
 * Shared Types & Constants
 * ========================================================================= */
typedef enum {
    COLOR_DEFAULT = 0,
    COLOR_GREEN,
    COLOR_YELLOW,
    COLOR_RED,
    COLOR_CYAN
} ConsoleColor;

typedef enum {
    CAT_FOOD = 0,
    CAT_TRANSPORT,
    CAT_STUDY,
    CAT_HOSTEL,
    CAT_ENTERTAINMENT,
    CAT_OTHERS
} ExpenseCategory;

extern const char *CATEGORY_NAMES[NUM_CATEGORIES];

typedef struct {
    char name[MAX_NAME_LEN];
    char pin[PIN_LEN];
    double monthlyBudget;
} UserProfile;

typedef struct {
    int id;
    char date[DATE_LEN];
    int category;
    char description[MAX_DESC_LEN];
    double amount;
} Expense;

/* =========================================================================
 * Shared Console Helpers (src/main.c)
 * ========================================================================= */
void setConsoleColor(ConsoleColor color);
void printError(const char *fmt, ...);
void clearScreen(void);
void pauseScreen(void);

/* =========================================================================
 * Module 1: Security & Validation (src/security.c)
 * ========================================================================= */
int loadUserProfile(UserProfile *profile);
int saveUserProfile(const UserProfile *profile);
void registerUser(UserProfile *profile);
int authenticateUser(const UserProfile *profile);
void updateMonthlyBudget(UserProfile *profile);
void getCurrentDate(char *buffer, size_t size);

int getSafeInt(const char *prompt, int min, int max);
double getSafeDouble(const char *prompt, double min, double max);
void getSafeString(const char *prompt, char *buffer, size_t size);
void getSafePin(const char *prompt, char *pinBuffer, size_t size);

/* =========================================================================
 * Module 2: Expense Management & File Persistence (src/expenses.c)
 * ========================================================================= */
int loadExpenses(Expense expenses[], int *count, int *nextId);
int saveExpenses(const Expense expenses[], int count);
void addExpense(Expense expenses[], int *count, int *nextId);
void viewExpenses(const Expense expenses[], int count);
void editExpense(Expense expenses[], int count);
void deleteExpense(Expense expenses[], int *count);
const char *getCategoryName(int categoryIndex);

/* =========================================================================
 * Module 3: Analytics, Alerts & Organization (src/analytics.c)
 * ========================================================================= */
double calculateTotalSpending(const Expense expenses[], int count);
void showBudgetDashboard(const UserProfile *profile, const Expense expenses[], int count);
void showCategoryBarChart(const Expense expenses[], int count);
void searchExpenses(const Expense expenses[], int count);
void sortExpensesMenu(Expense expenses[], int count);

#endif /* TRACKER_H */
