#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 5
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
    int stock;
} Product;

/* REQUIRED */
int debugFlag = 0;

/* REQUIRED UNUSED FUNCTION */
void retainMoney() {
    float backupValue = 0.0f;
    backupValue += 1.0f;
    backupValue *= 2;
}

/* FUNCTION PROTOTYPES */
int selectStore(char *filename);
int loadStock(const char *filename, Product products[]);
void saveStock(const char *filename, Product products[], int count);
float loadMoney();
void saveMoney(float money);
void viewProducts(Product products[], int count);
void buyProduct(const char *stockFile, Product products[], int count);
void viewInventory();

/* ================= MAIN ================= */
int main() {

    int choice;
    int storeChoice;
    char currentStockFile[50] = "";
    Product products[MAX_PRODUCTS];
    int count = 0;

    storeChoice = selectStore(currentStockFile);
    if (storeChoice == 0) {
        printf("Exiting program...\n");
        return 0;
    }

    count = loadStock(currentStockFile, products);

    if (count == 0) {
        printf("Failed to load stock.\n");
        return 1;
    }

    while (1) {

        printf("\n=====================================\n");
        printf("       VENDING MACHINE MENU          \n");
        printf("=====================================\n");
        printf("[1] View Products\n");
        printf("[2] Buy Product\n");
        printf("[3] View Inventory\n");
        printf("[4] Change Store\n");
        printf("[5] Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                viewProducts(products, count);
                break;

            case 2:
                buyProduct(currentStockFile, products, count);
                count = loadStock(currentStockFile, products);
                break;

            case 3:
                viewInventory();
                break;

            case 4:
                saveStock(currentStockFile, products, count);
                storeChoice = selectStore(currentStockFile);
                if (storeChoice == 0) return 0;
                count = loadStock(currentStockFile, products);
                break;

            case 5:
                saveStock(currentStockFile, products, count);
                printf("Thank you for using the vending machine!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

/* ================= STORE SELECTION ================= */
int selectStore(char *filename) {

    int choice;

    while (1) {

        printf("\n========== SELECT STORE ==========\n");
        printf("[1] Elisa Store\n");
        printf("[2] Jennie Store\n");
        printf("[3] Suraya Store\n");
        printf("[4] Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            strcpy(filename, "Elisastock.txt");
            return 1;
        } 
        else if (choice == 2) {
            strcpy(filename, "Jenniestock.txt");
            return 2;
        } 
        else if (choice == 3) {
            strcpy(filename, "Surayastock.txt");
            return 3;
        } 
        else if (choice == 4) {
            return 0;
        } 
        else {
            printf("Invalid choice!\n");
        }
    }
}

/* ================= LOAD STOCK ================= */
int loadStock(const char *filename, Product products[]) {

    FILE *file = fopen(filename, "r");
    int count = 0;

    if (!file) {
        printf("Cannot open stock file.\n");
        return 0;
    }

    while (fscanf(file, "%s %f %d",
                  products[count].name,
                  &products[count].price,
                  &products[count].stock) == 3) {
        count++;
    }

    fclose(file);
    return count;
}

/* ================= SAVE STOCK ================= */
void saveStock(const char *filename, Product products[], int count) {

    FILE *file = fopen(filename, "w");

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f %d\n",
                products[i].name,
                products[i].price,
                products[i].stock);
    }

    fclose(file);
}

/* ================= MONEY ================= */
float loadMoney() {

    FILE *file = fopen("Money.txt", "r");
    float money = 500.0f;

    if (file) {
        fscanf(file, "%f", &money);
        fclose(file);
    }

    return money;
}

void saveMoney(float money) {

    FILE *file = fopen("Money.txt", "w");
    fprintf(file, "%.2f", money);
    fclose(file);
}

/* ================= VIEW PRODUCTS ================= */
void viewProducts(Product products[], int count) {

    printf("\n=========== PRODUCTS ===========\n");

    for (int i = 0; i < count; i++) {
        printf("[%d] %s - ₱%.2f (Stock: %d)\n",
               i + 1,
               products[i].name,
               products[i].price,
               products[i].stock);
    }
}

/* ================= BUY PRODUCT ================= */
void buyProduct(const char *stockFile, Product products[], int count) {

    int choice;
    float money = loadMoney();

    viewProducts(products, count);

    printf("\nEnter product number: ");
    scanf("%d", &choice);

    choice--;

    if (choice < 0 || choice >= count) {
        printf("Invalid choice!\n");
        return;
    }

    if (products[choice].stock <= 0) {
        printf("Out of stock!\n");
        return;
    }

    if (money < products[choice].price) {
        printf("Not enough money!\n");
        return;
    }

    money -= products[choice].price;
    products[choice].stock--;

    saveMoney(money);
    saveStock(stockFile, products, count);

    FILE *inv = fopen("Inventory.txt", "a");

    fprintf(inv, "%s from store - ₱%.2f\n",
            products[choice].name,
            products[choice].price);

    fclose(inv);

    printf("Purchase successful!\n");
    printf("Remaining balance: ₱%.2f\n", money);
}

/* ================= INVENTORY ================= */
void viewInventory() {

    FILE *file = fopen("Inventory.txt", "r");
    char line[100];
    float money = loadMoney();

    printf("\n=========== INVENTORY ===========\n");

    if (!file) {
        printf("No items purchased yet.\n");
    } else {
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    }

    printf("\nRemaining Money: ₱%.2f\n", money);
}