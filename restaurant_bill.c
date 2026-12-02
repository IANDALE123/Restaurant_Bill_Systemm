
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ORDERS 100
#define MENU_SIZE 10

// Structure for menu items
typedef struct {
    int id;
    char name[50];
    double price;
} MenuItem;

// Structure for customer orders
typedef struct {
    int itemIndex;
    int quantity;
    double amount;
} Order;

// Restaurant menu
MenuItem menu[MENU_SIZE] = {
    {1, "Chicken Adobo", 120.00},
    {2, "Pork Sinigang", 150.00},
    {3, "Fried Chicken", 130.00},
    {4, "Beef Steak", 180.00},
    {5, "Pork BBQ",  85.00},
    {6, "Spaghetti", 100.00},
    {7, "French Fries", 65.00},
    {8, "Softdrinks", 30.00},
    {9, "Bottled Water", 20.00},
    {10, "Iced Tea", 35.00}
};

Order orders[MAX_ORDERS];
int orderCount = 0;

// Function declarations
void displayHeader();
void displayMenu();
void displayOrders();
void addOrder();
void checkout();
int getInteger(const char prompt[]);
double getAmount(const char prompt[]);
void pauseScreen();

// Display system header
void displayHeader() {
    printf("\n");
    printf("====================================================\n");
    printf("             RESTAURANT BILLING SYSTEM              \n");
    printf("====================================================\n");
}

// Display restaurant menu
void displayMenu() {
    int i;

    printf("\n");
    printf("===================== FOOD MENU ====================\n");
    printf("%-5s %-30s %12s\n", "No.", "Food / Drinks", "Price");
    printf("----------------------------------------------------\n");

    for (i = 0; i < MENU_SIZE; i++) {
        printf("%-5d %-30s PHP %8.2f\n",
               menu[i].id, menu[i].name, menu[i].price);
    }

    printf("----------------------------------------------------\n");
    printf("0. Back to Main Menu\n");
}

// Get valid integer input
int getInteger(const char prompt[]) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            exit(0);
        }

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != input && *end == '\0' &&
            value >= -2147483647L && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Please enter a whole number.\n");
    }
}

// Get valid amount input
double getAmount(const char prompt[]) {
    char input[100];
    char *end;
    double value;

    while (1) {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            exit(0);
        }

        value = strtod(input, &end);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != input && *end == '\0' &&
            value >= 0 && value <= 1000000000.0) {
            return value;
        }

        printf("Invalid amount! Please enter a valid positive amount.\n");
    }
}

// Add customer order
void addOrder() {
    int choice, quantity, i;

    displayMenu();

    while (1) {
        choice = getInteger("\nEnter item number: ");

        if (choice == 0) {
            return;
        }

        if (choice < 1 || choice > MENU_SIZE) {
            printf("Invalid item number! Try again.\n");
            continue;
        }

        if (orderCount >= MAX_ORDERS) {
            printf("Order limit reached!\n");
            return;
        }

        quantity = getInteger("Enter quantity: ");

        if (quantity <= 0 || quantity > 1000) {
            printf("Quantity must be between 1 and 1000.\n");
            continue;
        }

        i = choice - 1;

        orders[orderCount].itemIndex = i;
        orders[orderCount].quantity = quantity;
        orders[orderCount].amount = menu[i].price * quantity;

        orderCount++;

        printf("\n");
        printf("============================================\n");
        printf("        ORDER ADDED SUCCESSFULLY!\n");
        printf("============================================\n");

        printf("Item: %s\n", menu[i].name);
        printf("Quantity: %d\n", quantity);
        printf("Amount: PHP %.2f\n", menu[i].price * quantity);

        break;
    }
}

// Display current orders
void displayOrders() {
    int i;

    printf("\n================ CURRENT ORDERS ================\n");

    if (orderCount == 0) {
        printf("No orders available.\n");
        return;
    }

    printf("%-5s %-25s %8s %12s\n",
           "No.", "Item", "Qty", "Amount");
    printf("-------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        printf("%-5d %-25s %8d PHP %8.2f\n",
               i + 1,
               menu[orders[i].itemIndex].name,
               orders[i].quantity,
               orders[i].amount);
    }

    printf("-------------------------------------------------\n");
}

// Checkout and generate receipt
void checkout() {
    int i, discountType;
    double subtotal = 0;
    double discountRate = 0;
    double discount = 0;
    double total;
    double cash;
    double change;
    char customerName[100];

    if (orderCount == 0) {
        printf("\nNo orders to checkout!\n");
        return;
    }

    printf("\n================ CUSTOMER DETAILS ================\n");

    printf("Enter customer name: ");

    if (fgets(customerName, sizeof(customerName), stdin) == NULL) {
        return;
    }

    customerName[strcspn(customerName, "\n")] = '\0';

    if (strlen(customerName) == 0) {
        strcpy(customerName, "Walk-in Customer");
    }

    // Calculate subtotal
    for (i = 0; i < orderCount; i++) {
        subtotal += orders[i].amount;
    }

    printf("\n============== DISCOUNT CATEGORY ================\n");
    printf("1. Regular Customer (No Discount)\n");
    printf("2. Senior Citizen (20%% Discount)\n");
    printf("3. PWD (20%% Discount)\n");

    while (1) {
        discountType = getInteger("\nSelect discount type: ");

        if (discountType >= 1 && discountType <= 3) {
            break;
        }

        printf("Invalid selection! Choose 1, 2, or 3.\n");
    }

    if (discountType == 2 || discountType == 3) {
        discountRate = 0.20;
    }

    discount = subtotal * discountRate;
    total = subtotal - discount;

    printf("\n================ PAYMENT ========================\n");
    printf("Subtotal:       PHP %.2f\n", subtotal);
    printf("Discount:       PHP %.2f\n", discount);
    printf("Total Amount:   PHP %.2f\n", total);

    while (1) {
        cash = getAmount("\nEnter cash payment: PHP ");

        if (cash >= total) {
            break;
        }

        printf("Insufficient payment! Please enter at least PHP %.2f\n",
               total);
    }

    change = cash - total;

    // Print receipt
    printf("\n\n");
    printf("====================================================\n");
    printf("                 RESTAURANT RECEIPT                 \n");
    printf("====================================================\n");

    printf("Customer: %s\n", customerName);

    if (discountType == 1) {
        printf("Customer Type: Regular\n");
    } else if (discountType == 2) {
        printf("Customer Type: Senior Citizen\n");
    } else {
        printf("Customer Type: PWD\n");
    }

    printf("----------------------------------------------------\n");
    printf("%-25s %5s %14s\n", "Item", "Qty", "Amount");
    printf("----------------------------------------------------\n");

    for (i = 0; i < orderCount; i++) {
        printf("%-25s %5d PHP %10.2f\n",
               menu[orders[i].itemIndex].name,
               orders[i].quantity,
               orders[i].amount);
    }

    printf("----------------------------------------------------\n");
    printf("%-30s PHP %10.2f\n", "Subtotal:", subtotal);
    printf("%-30s PHP %10.2f\n", "Discount:", discount);
    printf("----------------------------------------------------\n");
    printf("%-30s PHP %10.2f\n", "TOTAL:", total);
    printf("%-30s PHP %10.2f\n", "Cash:", cash);
    printf("%-30s PHP %10.2f\n", "Change:", change);

    printf("====================================================\n");
    printf("             THANK YOU FOR DINING!\n");
    printf("                 COME AGAIN!\n");
    printf("====================================================\n");

    // Clear orders after successful payment
    orderCount = 0;
}

// Pause screen
void pauseScreen() {
    printf("\nPress ENTER to continue...");
    getchar();
}

// Main function
int main() {
    int choice;

    while (1) {
        displayHeader();

        printf("\n");
        printf("                    MAIN MENU\n");
        printf("----------------------------------------------------\n");
        printf("1. Display Food Menu\n");
        printf("2. Add Customer Order\n");
        printf("3. View Current Orders\n");
        printf("4. Checkout / Generate Receipt\n");
        printf("5. Exit System\n");
        printf("----------------------------------------------------\n");

        choice = getInteger("Enter your choice: ");

        switch (choice) {
            case 1:
                displayMenu();
                pauseScreen();
                break;

            case 2:
                addOrder();
                pauseScreen();
                break;

            case 3:
                displayOrders();
                pauseScreen();
                break;

            case 4:
                checkout();
                pauseScreen();
                break;

            case 5:
                printf("\nThank you for using Restaurant Billing System!\n");
                printf("Goodbye!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please select 1 to 5.\n");
                pauseScreen();
        }
    }

    return 0;
}
