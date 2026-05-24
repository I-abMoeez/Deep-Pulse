#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define USER_FILE "users.txt"
#define RECORD_FILE "sleep_records.txt"
#define CONSOLE_WIDTH 80

typedef struct {
    char username[50];
    char password[50];
} User;

typedef struct {
    char username[50];
    char date[20];
    char wakeUpTime[10];
    int sleepDuration;
    char recommendedSleepTime[10];
    int sleepQuality;
} SleepRecord;

// Function prototypes
void displayMenu();
void displayUserMenu();
void printCentered(const char *text);
void printCenteredInput(const char *text);
int loginOrRegister(char *loggedInUser);
void registerUser();
int loginUser(char *loggedInUser);
void calculateSleepTimes(const char *username);
void saveSleepRecord(SleepRecord record);
void viewSleepHistory(const char *username);
void sleepConsistencyChecker(const char *username);
void analyzeSleepQuality(const char *username);
void clearInputBuffer();
void trim(char *str);
int userExists(const char *username);

// Function to print centered text
void printCentered(const char *text) {
    int padding = (CONSOLE_WIDTH - strlen(text)) / 2;
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s\n", text);
}

// Function to print centered input prompts
void printCenteredInput(const char *text) {
    int padding = (CONSOLE_WIDTH - strlen(text)) / 2;
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s", text); // No newline for input
}

// Trim leading and trailing whitespace from string
void trim(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) {
        *str = '\0';
        return;
    }

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    // Write new null terminator character
    *(end + 1) = '\0';
}

// Check if username already exists in users.txt
int userExists(const char *username) {
    FILE *file = fopen(USER_FILE, "r");
    if (!file) return 0;

    char line[256];
    char fileUser[50];
    char dummy[50];
    while (fgets(line, sizeof(line), file)) {
        trim(line);
        if (sscanf(line, "%s %s", fileUser, dummy) == 2 && strcmp(fileUser, username) == 0) {
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}

// Main program
int main() {
    char loggedInUser[50];
    int choice;

    if (!loginOrRegister(loggedInUser)) {
        printCentered("Exiting the program. Goodbye!");
        return 0;
    }

    while (1) {
        displayUserMenu();
        printCenteredInput("Enter your choice (1-5): ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                calculateSleepTimes(loggedInUser);
                break;
            case 2:
                viewSleepHistory(loggedInUser);
                break;
            case 3:
                sleepConsistencyChecker(loggedInUser);
                break;
            case 4:
                analyzeSleepQuality(loggedInUser);
                break;
            case 5:
                printCentered("Thank you for using Deep Pulse!");
                exit(0);
            default:
                printCentered("Invalid choice. Please try again.");
        }
    }

    return 0;
}

// Function to display the main menu
void displayMenu() {
    printf("\n");
    printCentered("---------------------------------------------");
    printCentered("|                 Deep Pulse                 |");
    printCentered("|          Designed by Avalon               |");
    printCentered("---------------------------------------------");
    printCentered("1. Register");
    printCentered("2. Log In");
    printCentered("3. Exit");
    printCentered("---------------------------------------------");
}

// Function to display user-specific menu
void displayUserMenu() {
    printf("\n");
    printCentered("---------------------------------------------");
    printCentered("1. Calculate Sleep Times");
    printCentered("2. View Sleep History");
    printCentered("3. Check Sleep Consistency");
    printCentered("4. Analyze Sleep Quality");
    printCentered("5. Exit");
    printCentered("---------------------------------------------");
}

// Login or Register Function
int loginOrRegister(char *loggedInUser) {
    int choice;

    while (1) {
        displayMenu();
        printCenteredInput("Enter your choice (1-3): ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            registerUser();
        } else if (choice == 2) {
            if (loginUser(loggedInUser)) return 1;
        } else if (choice == 3) {
            return 0;
        } else {
            printCentered("Invalid choice. Please try again.");
        }
    }
}

// Register a new user
void registerUser() {
    User newUser;

    printCenteredInput("Enter a username: ");
    fgets(newUser.username, sizeof(newUser.username), stdin);
    strtok(newUser.username, "\n");
    trim(newUser.username);

    printCenteredInput("Enter a password: ");
    fgets(newUser.password, sizeof(newUser.password), stdin);
    strtok(newUser.password, "\n");
    trim(newUser.password);

    if (userExists(newUser.username)) {
        printCentered("Username already exists. Please choose another.");
        return;
    }

    FILE *file = fopen(USER_FILE, "a");
    if (file) {
        fprintf(file, "%s %s\n", newUser.username, newUser.password);
        fclose(file);
        printCentered("Registration successful! You can now log in.");
    } else {
        printCentered("Error creating user file.");
    }
}

// Login existing user - Robust version with line parsing
int loginUser(char *loggedInUser) {
    char inputUsername[50], inputPassword[50];

    printCenteredInput("Enter username: ");
    fgets(inputUsername, sizeof(inputUsername), stdin);
    strtok(inputUsername, "\n");
    trim(inputUsername);

    printCenteredInput("Enter password: ");
    fgets(inputPassword, sizeof(inputPassword), stdin);
    strtok(inputPassword, "\n");
    trim(inputPassword);

    FILE *file = fopen(USER_FILE, "r");
    if (!file) {
        printCentered("No users registered yet. Please register first.");
        return 0;
    }

    char line[256];
    char fileUser[50];
    char filePass[50];
    while (fgets(line, sizeof(line), file)) {
        trim(line);
        if (sscanf(line, "%s %s", fileUser, filePass) == 2 &&
            strcmp(fileUser, inputUsername) == 0 && strcmp(filePass, inputPassword) == 0) {
            strcpy(loggedInUser, fileUser);
            printCentered("Login successful! Welcome back.");
            fclose(file);
            return 1;
        }
    }

    printCentered("Invalid credentials. Please try again.");
    fclose(file);
    return 0;
}

// Function to calculate sleep times
void calculateSleepTimes(const char *username) {
    SleepRecord record;
    int hours, minutes, totalMinutes;

    strcpy(record.username, username);

    printCenteredInput("Enter today's date (DD/MM/YYYY): ");
    fgets(record.date, sizeof(record.date), stdin);
    strtok(record.date, "\n");

    printCenteredInput("Enter wake-up time (HH:MM 24-hr format): ");
    fgets(record.wakeUpTime, sizeof(record.wakeUpTime), stdin);
    sscanf(record.wakeUpTime, "%d:%d", &hours, &minutes);

    printCenteredInput("Enter sleep duration (hours, 1-24): ");
    scanf("%d", &record.sleepDuration);
    clearInputBuffer();

    // Validate sleep duration
    if (record.sleepDuration < 1 || record.sleepDuration > 24) {
        printCentered("Invalid sleep duration! Using 8 hours.");
        record.sleepDuration = 8;
    }

    printCenteredInput("Enter sleep quality (1-10): ");
    scanf("%d", &record.sleepQuality);
    clearInputBuffer();

    totalMinutes = (hours * 60 + minutes) - (record.sleepDuration * 60);
    sprintf(record.recommendedSleepTime, "%02d:%02d", (totalMinutes / 60) % 24, totalMinutes % 60);

    printCentered("Recommended Sleep Time:");
    char result[50];
    sprintf(result, "Go to bed at %s", record.recommendedSleepTime);
    printCentered(result);

    saveSleepRecord(record);
    printCentered("Record saved successfully.");
}

// Save sleep record
void saveSleepRecord(SleepRecord record) {
    FILE *file = fopen(RECORD_FILE, "a");
    if (!file) {
        printCentered("Error saving record.");
        return;
    }

    fprintf(file, "%s|%s|%s|%d|%s|%d\n", record.username, record.date, record.wakeUpTime,
            record.sleepDuration, record.recommendedSleepTime, record.sleepQuality);
    fclose(file);
}

// View sleep history
void viewSleepHistory(const char *username) {
    FILE *file = fopen(RECORD_FILE, "r");
    char line[256];
    int found = 0;

    if (!file) {
        printCentered("No sleep records found.");
        return;
    }

    printCentered("Your Sleep History:");
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, username)) {
            printCentered(line);
            found = 1;
        }
    }

    if (!found) printCentered("No records found.");
    fclose(file);
}

// Check sleep consistency
void sleepConsistencyChecker(const char *username) {
    FILE *file = fopen(RECORD_FILE, "r");
    char line[256];
    int lastWakeTime = -1;
    int consistencyCount = 0;

    if (!file) {
        printCentered("No sleep records found.");
        return;
    }

    printCentered("Checking Sleep Consistency:");
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, username)) {
            int hours, minutes;
            sscanf(line, "%*s|%*s|%d:%d", &hours, &minutes);
            if (lastWakeTime != -1 && (hours * 60 + minutes) - lastWakeTime < 5) {
                consistencyCount++;
            }
            lastWakeTime = hours * 60 + minutes;
        }
    }

    if (consistencyCount > 0) {
        printCentered("You have had inconsistent wake-up times!");
    } else {
        printCentered("Your wake-up times are consistent.");
    }

    fclose(file);
}

// Analyze sleep quality
void analyzeSleepQuality(const char *username) {
    int totalSleepQuality = 0;
    int recordCount = 0;
    FILE *file = fopen(RECORD_FILE, "r");
    char line[256];

    if (!file) {
        printCentered("No sleep records found.");
        return;
    }

    printCentered("Analyzing Sleep Quality:");
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, username)) {
            SleepRecord rec;
            if (sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%[^|]|%d", rec.username, rec.date, rec.wakeUpTime,
                       &rec.sleepDuration, rec.recommendedSleepTime, &rec.sleepQuality) == 6) {
                totalSleepQuality += rec.sleepQuality;
                recordCount++;
            }
        }
    }

    if (recordCount > 0) {
        printCentered("Your average sleep quality is:");
        char result[50];
        sprintf(result, "%.1f/10 (%.0f%%)", (double)totalSleepQuality / recordCount, 
                (double)totalSleepQuality / (recordCount * 10) * 100);
        printCentered(result);
    } else {
        printCentered("No sleep quality data available.");
    }

    fclose(file);
}

// Clear input buffer to handle leftover newline characters
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
