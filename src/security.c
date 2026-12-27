#include "tracker.h"

/* =========================================================================
 * Module 1: Security & Validation
 * ========================================================================= */

int loadUserProfile(UserProfile *profile) {
    char line[64];
    char* endptr = NULL;

    if (profile == NULL) {
        return 0;
    }

    FILE* fp = fopen(PROFILE_FILE, "r");
    if (fp == NULL) {
        return 0;
    }

    // get name
    if (fgets(profile->name, sizeof(profile->name), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    profile->name[strcspn(profile->name, "\r\n")] = '\0';
    if (profile->name[0] == '\0') {
        fclose(fp);
        return 0;
    }


    // get pin
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    line[strcspn(line, "\r\n")] = '\0';
    if (strlen(line) != PIN_LEN - 1) {
        fclose(fp);
        return 0;
    }
    memcpy(profile->pin, line, PIN_LEN);

    //get budget
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    line[strcspn(line, "\r\n")] = '\0';

    errno = 0;
    profile->monthlyBudget = strtod(line, &endptr);
    if (errno == ERANGE || line[0] == '\0' || *endptr != '\0' || !(profile->monthlyBudget > 0.0)) {
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

int saveUserProfile(const UserProfile *profile) {
    if (profile == NULL) {
        return 0;
    }

    FILE* fp = fopen(PROFILE_FILE, "w");
    if (fp == NULL) {
        return 0;
    }

    fprintf(fp, "%s\n", profile->name);
    fprintf(fp, "%s\n", profile->pin);
    fprintf(fp, "%.2f\n", profile->monthlyBudget);

    fclose(fp);
    return 1;
}

void registerUser(UserProfile *profile) {
    char confirmPin[PIN_LEN];

    getSafeString("Enter your name: ", profile->name, sizeof(profile->name));

    while (1) {
        getSafePin("Enter 4 digit PIN: ", profile->pin, sizeof(profile->pin));
        getSafePin("Re-enter your PIN: ", confirmPin, sizeof(confirmPin));

        if (strcmp(profile->pin, confirmPin) == 0) {
            break;
        }
        else {
            printError("PINs do not match. Please try again.\n");
        }
    }
    profile->monthlyBudget = getSafeDouble("Enter your preferred monthly budget: ", 1.00, 9999.99);

    if (!saveUserProfile(profile)) {
        printError("Failed to save user profile.\n");
    }
}

int authenticateUser(const UserProfile *profile) {
    char pinCheck[PIN_LEN];
    int attempts = MAX_PIN_ATTEMPTS;

    if (profile == NULL) {
        return 0;
    }

    printf("Welcom back, %s\n\n", profile->name);

    for (int i = 0; i < MAX_PIN_ATTEMPTS; i++) {
        getSafePin("Enter 4 digit PIN: ", pinCheck, sizeof(pinCheck));

        if (strcmp(pinCheck, profile->pin) == 0) {
            return 1;
        }

        if (--attempts > 0) {
            printError("Incorrect PIN. %d attempt(s) remaining.\n", attempts);
        }
    }
    return 0;
}

void updateMonthlyBudget(UserProfile *profile) {
    double newBudget;
    char line[64];

    if (profile == NULL) {
        return;
    }

    setConsoleColor(COLOR_CYAN);
    printf("Current monthly budget: %.2f\n", profile->monthlyBudget);
    setConsoleColor(COLOR_DEFAULT);

    while (1) {
        newBudget = getSafeDouble("Update your Monthly budget (0 to cancel): ", 0.00, 9999.99);

        if (newBudget == 0.00) {
            printf("Update canceled.\n");
            return;
        }
        if (newBudget < 1) {
            printError("Minimum budget is RM 1.00 (or enter 0 to cancel).\n");
            continue;
        }
        break;
    }

    if (newBudget > profile->monthlyBudget) {
        setConsoleColor(COLOR_YELLOW);
        printf("Consider your budget. Stick to your budget to maintain financial health.\n");
        setConsoleColor(COLOR_DEFAULT);

        while (1) {
            getSafeString("Are you sure you want to increase it? (y/n): ", line, sizeof(line));

            char confirmChanges = (char)tolower((unsigned char)line[0]);
            if (line[1] == '\0' && confirmChanges == 'y') {
                profile->monthlyBudget = newBudget;
                break;
            }
            else if (line[1] == '\0' && confirmChanges == 'n') {
                return;
            }
            else {
                printError("Invalid choice. Please enter 'y' or 'n'.\n");
            }
        }
    }
    else {
        profile->monthlyBudget = newBudget;
    }

    if (saveUserProfile(profile)) {
        printf("Monthly budget updated to RM %.2f\n", profile->monthlyBudget);
    }
    else {
        printError("Warning: Budget updated in memory, but failed to save to file.\n");
    }
}

void getCurrentDate(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local != NULL && size >= DATE_LEN) {
        strftime(buffer, size, "%Y-%m-%d", local);
    } else if (size > 0) {
        buffer[0] = '\0';
    }
}

static void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void printError(const char* fmt, ...) {
    va_list args;
    setConsoleColor(COLOR_RED);
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    setConsoleColor(COLOR_DEFAULT);
}

int getSafeInt(const char *prompt, int min, int max) {
    char line[64];
    char *endptr = NULL;
    long value = 0;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;
        }
        if (strchr(line, '\n') == NULL) {
            clearInputBuffer();
            printError("Input too long. Please try again.\n");
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            printError("Input cannot be empty. Please enter a number (%d-%d).\n", min, max);
            continue;
        }

        errno = 0;
        value = strtol(line, &endptr, 10);
        if (errno == ERANGE || isspace((unsigned char)line[0]) || *endptr != '\0' || value < min || value > max) {
            printError("Invalid input. Enter a whole number between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

double getSafeDouble(const char *prompt, double min, double max) {
    char line[64];
    char* endptr = NULL;
    double value = 0.0;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;
        }
        if (strchr(line, '\n') == NULL) {
            clearInputBuffer();
            printError("Input too long. Please try again.\n");
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            printError("Input cannot be empty. Please enter a number (%.2f-%.2f).\n", min, max);
            continue;
        }

        errno = 0;
        value = strtod(line, &endptr);
        if (errno == ERANGE || isspace((unsigned char)line[0]) || *endptr != '\0' || !(value >= min && value <= max)) {
            printError("Invalid input. Enter a number between %.2f and %.2f.\n", min, max);
            continue;
        }
        return value;
    }
}

void getSafeString(const char *prompt, char *buffer, size_t size) {
    if (buffer == NULL || size < 2) {
        return;
    }

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }
        if (strchr(buffer, '\n') == NULL) {
            clearInputBuffer();
            printError("Input too long (max %lu characters). Please try again.\n", (unsigned long)(size - 1));
            continue;
        }

        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (buffer[0] == '\0' || isspace((unsigned char)buffer[0])) {
            printError("Input cannot be empty or start with a space. Please try again.\n");
            continue;
        }
        return;
    }
}

void getSafePin(const char *prompt, char *pinBuffer, size_t size) {
    char line[64];

    if (pinBuffer == NULL || size < PIN_LEN) {
        return;
    }

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            pinBuffer[0] = '\0';
            return;
        }
        if (strchr(line, '\n') == NULL) {
            clearInputBuffer();
            printError("PIN must be exactly %d digits.\n", PIN_LEN - 1);
            continue;
        }

        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) != PIN_LEN - 1) {
            printError("PIN must be exactly %d digits.\n", PIN_LEN - 1);
            continue;
        }

        int is_all_digit = 1;
        for (int i = 0; line[i] != '\0'; i++) {
            if (!isdigit((unsigned char)line[i])) {
                is_all_digit = 0;
                break;
            }
        }
        if (!is_all_digit) {
            printError("PIN must contain digits only (0-9).\n");
            continue;
        }

        memcpy(pinBuffer, line, PIN_LEN);
        return;
    }
}
