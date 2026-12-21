#include <stdio.h>
#include <stdlib.h>

#define CURRENCY_COUNT 6
#define LOG_FILE "conversion_history.txt"

typedef struct {
    char code[4];
    char name[25];
    double rateToINR; /* 1 unit of this currency = rateToINR in INR */
} Currency;

void displayCurrencies(const Currency currencies[], int count) {
    printf("\nAvailable Currencies (Relative to INR):\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %-4s - %-22s (1 %s = %.2f INR)\n",
               i + 1,
               currencies[i].code,
               currencies[i].name,
               currencies[i].code,
               currencies[i].rateToINR);
    }
    printf("---------------------------------------------------\n");
}

void clearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

double convertCurrency(double amount, double fromRateToINR, double toRateToINR) {
    double amountInINR = amount * fromRateToINR;
    return amountInINR / toRateToINR;
}

void logConversion(const char *fromCode, const char *toCode, double amount, double converted) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        printf("Warning: Could not open %s to save conversion history.\n", LOG_FILE);
        return;
    }
    fprintf(fp, "%.2f %s -> %.2f %s\n", amount, fromCode, converted, toCode);
    fclose(fp);
}

void showHistory(void) {
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("\nNo conversion history found yet.\n");
        return;
    }

    printf("\n=== Conversion History ===\n");
    char line[128];
    int hasLines = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
        hasLines = 1;
    }
    if (!hasLines) {
        printf("History file is empty.\n");
    }
    printf("==========================\n");
    fclose(fp);
}

int main(void) {
    Currency currencies[CURRENCY_COUNT] = {
        {"INR", "Indian Rupee", 1.00},
        {"USD", "US Dollar", 84.50},
        {"EUR", "Euro", 91.20},
        {"GBP", "British Pound", 107.40},
        {"JPY", "Japanese Yen", 0.56},
        {"AED", "UAE Dirham", 23.00}
    };

    int choice;

    do {
        printf("\n=== Currency Converter ===\n");
        printf("1. Convert Currency\n");
        printf("2. View Supported Currencies\n");
        printf("3. View Conversion History\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearBuffer();
            choice = 0;
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: {
                int fromIdx, toIdx;
                double amount;

                displayCurrencies(currencies, CURRENCY_COUNT);

                printf("Select source currency number (1-%d): ", CURRENCY_COUNT);
                if (scanf("%d", &fromIdx) != 1 || fromIdx < 1 || fromIdx > CURRENCY_COUNT) {
                    printf("Invalid source currency selection.\n");
                    clearBuffer();
                    break;
                }
                clearBuffer();

                printf("Select target currency number (1-%d): ", CURRENCY_COUNT);
                if (scanf("%d", &toIdx) != 1 || toIdx < 1 || toIdx > CURRENCY_COUNT) {
                    printf("Invalid target currency selection.\n");
                    clearBuffer();
                    break;
                }
                clearBuffer();

                printf("Enter amount in %s: ", currencies[fromIdx - 1].code);
                if (scanf("%lf", &amount) != 1 || amount < 0.0) {
                    printf("Invalid amount! Enter a non-negative number.\n");
                    clearBuffer();
                    break;
                }
                clearBuffer();

                double result = convertCurrency(
                    amount,
                    currencies[fromIdx - 1].rateToINR,
                    currencies[toIdx - 1].rateToINR
                );

                printf("\nResult: %.2f %s = %.2f %s\n",
                       amount,
                       currencies[fromIdx - 1].code,
                       result,
                       currencies[toIdx - 1].code);

                logConversion(
                    currencies[fromIdx - 1].code,
                    currencies[toIdx - 1].code,
                    amount,
                    result
                );
                break;
            }
            case 2:
                displayCurrencies(currencies, CURRENCY_COUNT);
                break;
            case 3:
                showHistory();
                break;
            case 4:
                printf("Exiting Currency Converter. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}
