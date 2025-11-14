 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct MenuItem {
    int id;
    char name[50];
    float price;
};

int itemCount = 5;
struct MenuItem menu[MAX_ITEMS] = {
    {1, "Burger", 120.0},
    {2, "Pizza", 250.0},
    {3, "Sandwich", 100.0},
    {4, "French Fries", 80.0},
    {5, "Coke", 50.0}
};

// Function prototypes
void showMenu();
void addItem();
void modifyItem();
void deleteItem();
void placeOrder();
void saveBill(float total);

int main() {
    int choice;

    while (1) {
        printf("\n=====================================\n");
        printf("     ?? RESTAURANT MENU SYSTEM ??\n");
        printf("=====================================\n");
        printf("1. View Menu\n");
        printf("2. Add Item\n");
        printf("3. Modify Item\n");
        printf("4. Delete Item\n");
        printf("5. Place Order\n");
        printf("6. Exit\n");
        printf("-------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: showMenu(); break;
            case 2: addItem(); break;
            case 3: modifyItem(); break;
            case 4: deleteItem(); break;
            case 5: placeOrder(); break;
            case 6:
                printf("Thank you for using the system! ???\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void showMenu() {
    printf("\n----------- MENU -----------\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%d. %-15s ?%.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
    printf("-----------------------------\n");
}

void addItem() {
    if (itemCount >= MAX_ITEMS) {
        printf("Menu is full! Cannot add more items.\n");
        return;
    }

    struct MenuItem newItem;
    newItem.id = itemCount + 1;

    printf("Enter item name: ");
    scanf(" %[^\n]", newItem.name);

    printf("Enter price: ");
    scanf("%f", &newItem.price);

    menu[itemCount++] = newItem;
    printf("? Item added successfully!\n");
}

void modifyItem() {
    int id;
    showMenu();
    printf("Enter item ID to modify: ");
    scanf("%d", &id);

    if (id < 1 || id > itemCount) {
        printf("Invalid item ID!\n");
        return;
    }

    printf("Enter new name: ");
    scanf(" %[^\n]", menu[id - 1].name);

    printf("Enter new price: ");
    scanf("%f", &menu[id - 1].price);

    printf("? Item modified successfully!\n");
}

void deleteItem() {
    int id;
    showMenu();
    printf("Enter item ID to delete: ");
    scanf("%d", &id);

    if (id < 1 || id > itemCount) {
        printf("Invalid item ID!\n");
        return;
    }

    for (int i = id - 1; i < itemCount - 1; i++) {
        menu[i] = menu[i + 1];
        menu[i].id = i + 1;
    }
    itemCount--;
    printf("? Item deleted successfully!\n");
}

void placeOrder() {
    int id, qty;
    float total = 0;
    char again;

    FILE *bill = fopen("bill.txt", "w");
    if (!bill) {
        printf("Error creating bill file!\n");
        return;
    }

    fprintf(bill, "=====================================\n");
    fprintf(bill, "          ?? FOOD CORNER BILL ??\n");
    fprintf(bill, "=====================================\n");
    fprintf(bill, "Item\t\tQty\tPrice\n");
    fprintf(bill, "-------------------------------------\n");

    do {
        showMenu();
        printf("Enter item ID to order: ");
        scanf("%d", &id);

        if (id < 1 || id > itemCount) {
            printf("Invalid item ID!\n");
            continue;
        }

        printf("Enter quantity: ");
        scanf("%d", &qty);

        float cost = menu[id - 1].price * qty;
        total += cost;

        fprintf(bill, "%-15s %d\t?%.2f\n", menu[id - 1].name, qty, cost);
        printf("Added %d x %s to order (?%.2f)\n", qty, menu[id - 1].name, cost);

        printf("Order more items? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    fprintf(bill, "-------------------------------------\n");
    fprintf(bill, "Total Amount:\t\t?%.2f\n", total);
    fprintf(bill, "=====================================\n");
    fprintf(bill, "Thank you for dining with us! ???\n");
    fprintf(bill, "=====================================\n");

    fclose(bill);

    printf("\n?? Order placed successfully!\n");
    printf("Total: ?%.2f\n", total);
    printf("Bill saved as 'bill.txt'\n");
}
