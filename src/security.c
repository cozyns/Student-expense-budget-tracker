#include "tracker.h"

/* =========================================================================
 * Module 1: Security & Validation
 * ========================================================================= */

int loadUserProfile(UserProfile *profile) {
    /* TODO: Read name, PIN, and monthlyBudget from PROFILE_FILE.
     * Return 1 if loaded successfully, 0 if file does not exist or is invalid.
     */
    (void)profile;
    return 0;
}

int saveUserProfile(const UserProfile *profile) {
    /* TODO: Save UserProfile fields to PROFILE_FILE.
     * Return 1 on success, 0 on failure.
     */
    (void)profile;
    return 0;
}

void registerUser(UserProfile *profile) {
    /* TODO: Prompt for student name, 4-digit PIN, and monthly budget,
     * then call saveUserProfile(profile).
     */
    strcpy(profile->name, "Student");
    strcpy(profile->pin, "1234");
    profile->monthlyBudget = 500.00;
    printf("[TODO - Module 1] registerUser() stub using default demo profile.\n");
}

int authenticateUser(const UserProfile *profile) {
    /* TODO: Allow up to MAX_PIN_ATTEMPTS (3) tries to match profile->pin.
     * Return 1 if authenticated, 0 if locked out.
     */
    (void)profile;
    printf("[TODO - Module 1] authenticateUser() stub.\n");
    return 1;
}

void updateMonthlyBudget(UserProfile *profile) {
    /* TODO: Prompt for a new positive monthly budget and saveUserProfile(). */
    (void)profile;
    printf("[TODO - Module 1] updateMonthlyBudget() not yet implemented.\n");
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

int getSafeInt(const char *prompt, int min, int max) {
    char line[64];
    char *endptr = NULL;
    long value = 0;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return min;
        }

        /* Strip trailing newline */
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            printf("Input cannot be empty. Please enter a number (%d-%d).\n", min, max);
            continue;
        }

        value = strtol(line, &endptr, 10);
        if (*endptr != '\0' || value < min || value > max) {
            printf("Invalid input. Enter a whole number between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

double getSafeDouble(const char *prompt, double min, double max) {
    /* TODO: Implement crash-proof floating-point input using fgets + strtod. */
    (void)prompt;
    (void)min;
    (void)max;
    printf("[TODO - Module 1] getSafeDouble() not yet implemented.\n");
    return 0.0;
}

void getSafeString(const char *prompt, char *buffer, size_t size) {
    /* TODO: Implement non-empty string input (reject commas if needed for CSV). */
    (void)prompt;
    if (size > 0) {
        buffer[0] = '\0';
    }
    printf("[TODO - Module 1] getSafeString() not yet implemented.\n");
}

void getSafePin(const char *prompt, char *pinBuffer, size_t size) {
    /* TODO: Validate exactly 4 numeric digits ('0'-'9'). */
    (void)prompt;
    if (size >= PIN_LEN) {
        strcpy(pinBuffer, "0000");
    }
    printf("[TODO - Module 1] getSafePin() not yet implemented.\n");
}
