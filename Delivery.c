#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    char name[30];
    int price;
    int quantity;
} Item;

typedef struct {
    char method[20];
    char mobile[30];
    long refNo;
    int ewallet;
} Payment;

void showMenu(const char *title, const Item items[], int size);
void takeOrder(const char *title, Item items[], int size);
void printSection(const char *title, const Item items[], int size);
int calcTotal(const Item items[], int size);
void askPayment(int total, Payment *pay);
int processEwallet(const char *method, int total, Payment *pay);
int isValidMobile(const char *num);
void delay(int seconds);
void loading(const char *text);

int main() {
    srand((unsigned)time(NULL));

    Item food[5] = {
        {"Footlong", 98, 0},
        {"Burger", 50, 0},
        {"Pizza", 250, 0},
        {"Fries", 50, 0},
        {"Pancit Canton", 25, 0}
    };

    Item drink[5] = {
        {"Coca-cola", 15, 0},
        {"Sprite", 15, 0},
        {"Royal", 15, 0},
        {"C2", 20, 0},
        {"Water Bottle", 15, 0}
    };

    char answer[10];
    Payment pay;

    takeOrder("FOOD MENU", food, 5);

    do {
        printf("\nWould you like to add drinks? (Yes/No): ");
        scanf("%9s", answer);

        for (int i = 0; answer[i] != '\0'; i++) {
            answer[i] = tolower((unsigned char)answer[i]);
        }

        if (strcmp(answer, "yes") == 0) {
            takeOrder("DRINK MENU", drink, 5);
        } else if (strcmp(answer, "no") != 0) {
            printf("Please enter Yes or No only.\n");
        }
    } while (strcmp(answer, "yes") != 0 && strcmp(answer, "no") != 0);

    int total = calcTotal(food, 5) + calcTotal(drink, 5);
    askPayment(total, &pay);

    time_t now = time(NULL);

    printf("\n========== RECEIPT ==========\n");
    printf("Date/Time: %s", ctime(&now));
    printf("-----------------------------\n");
    printSection("FOODS:", food, 5);
    printSection("\nDRINKS:", drink, 5);
    printf("-----------------------------\n");
    printf("TOTAL: %d\n", total);
    printf("PAYMENT: %s\n", pay.method);

    if (pay.ewallet) {
        printf("Account: *******%s\n", pay.mobile + 7);
        printf("Ref No.: %09ld\n", pay.refNo);
        printf("Status : PAID\n");
    } else {
        printf("Status : Pay upon delivery\n");
    }

    printf("=============================\n");
    printf("Thank you for ordering!\n");

    return 0;
}

void takeOrder(const char *title, Item items[], int size) {
    int choice, qty;

    while (1) {
        showMenu(title, items, size);
        printf("\nChoose item (1-%d), Enter 0 to proceed: ", size);
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > size) {
            printf("Invalid choice!\n");
            continue;
        }

        printf("Quantity: ");
        scanf("%d", &qty);

        if (qty <= 0) {
            printf("Invalid quantity!\n");
            continue;
        }

        items[choice - 1].quantity += qty;
    }
}

void showMenu(const char *title, const Item items[], int size) {
    printf("\n ____________________________________\n");
    printf("| %-34s |\n", title);
    printf("|____________________________________|\n");
    printf("|No.\tName\t\tPrice\tQty  |");
    printf("\n|____________________________________|\n");

    for (int i = 0; i < size; i++) {
        printf("|%d\t%-14s\t%d\t%d    |\n", i + 1, items[i].name, items[i].price, items[i].quantity);
    }
    printf("|____________________________________|\n");
}

int calcTotal(const Item items[], int size) {
    int total = 0;

    for (int i = 0; i < size; i++) {
        total += items[i].price * items[i].quantity;
    }
    return total;
}

void printSection(const char *title, const Item items[], int size) {
    printf("%s\n", title);

    for (int i = 0; i < size; i++) {
        if (items[i].quantity > 0) {
            int sub = items[i].price * items[i].quantity;
            printf("  %-14s x%d = %d\n", items[i].name, items[i].quantity, sub);
        }
    }
}

void askPayment(int total, Payment *pay) {
    int choice;

    while (1) {
        printf("\nTotal to pay: %d\n", total);
        printf("PAYMENT METHOD\n");
        printf("1. Cash on Delivery\n");
        printf("2. GCash\n");
        printf("3. PayMaya\n");
        printf("Choose (1-3): ");
        scanf("%d", &choice);

        pay->ewallet = 0;
        pay->refNo = 0;
        pay->mobile[0] = '\0';

        if (choice == 1) {
            strcpy(pay->method, "Cash on Delivery");
            printf("\nPlease prepare %d for payment upon delivery.\n", total);
            return;
        }

        if (choice == 2 || choice == 3) {
            const char *method = (choice == 2) ? "GCash" : "PayMaya";
            strcpy(pay->method, method);

            if (processEwallet(method, total, pay)) {
                pay->ewallet = 1;
                return;
            }
            printf("\nPayment failed. Please choose a payment method again.\n");
            continue;
        }

        printf("Invalid choice!\n");
    }
}

int processEwallet(const char *method, int total, Payment *pay) {
    char mobile[30];
    int otp, entered, attempts;

    printf("\n--- %s PAYMENT ---\n", method);

    while (1) {
        printf("Enter %s mobile number (09XXXXXXXXX): ", method);
        scanf("%29s", mobile);

        if (isValidMobile(mobile)) {
            break;
        }
        printf("Invalid mobile number!\n");
    }
    strcpy(pay->mobile, mobile);

    otp = 100000 + rand() % 900000;
    loading("Sending OTP");
    printf("[SIMULATED SMS] Your %s OTP is: %d\n", method, otp);

    for (attempts = 3; attempts > 0; attempts--) {
        printf("Enter OTP: ");
        scanf("%d", &entered);

        if (entered == otp) {
            break;
        }
        printf("Wrong OTP! Attempts left: %d\n", attempts - 1);
    }

    if (attempts == 0) {
        return 0;
    }

    printf("\nPaying %d using %s...", total, method);
    loading("");
    printf("Payment successful!\n");

    pay->refNo = (long)(time(NULL) % 1000000000L);
    printf("Reference No.: %09ld\n", pay->refNo);

    return 1;
}

int isValidMobile(const char *num) {
    if (strlen(num) != 11) {
        return 0;
    }
    if (num[0] != '0' || num[1] != '9') {
        return 0;
    }
    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)num[i])) {
            return 0;
        }
    }
    return 1;
}

void delay(int seconds) {
    clock_t end = clock() + seconds * CLOCKS_PER_SEC;

    while (clock() < end) {
    }
}

void loading(const char *text) {
    printf("%s", text);

    for (int i = 0; i < 3; i++) {
        delay(1);
        printf(".");
        fflush(stdout);
    }
    printf("\n");
}