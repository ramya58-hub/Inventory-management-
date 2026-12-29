\\ This program is used to manage product inventory by adding, searching, and deleting products 
   it stores product details such as ID, name, quantity, and price in a file for future use. //


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

Product inventory[MAX];
int count = 0;

// Load inventory from file
void loadInventory() {
    FILE *fp = fopen("inventory.txt", "r");
    if (fp == NULL) return;
    while (fscanf(fp, "%d %s %d %f", &inventory[count].id, inventory[count].name,
                  &inventory[count].quantity, &inventory[count].price) != EOF) {
        count++;
    }
    fclose(fp);
}

// Save inventory to file
void saveInventory() {
    FILE *fp = fopen("inventory.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %d %.2f\n", inventory[i].id, inventory[i].name,
                inventory[i].quantity, inventory[i].price);
    }
    fclose(fp);
}

// Add a product
void addProduct() {
    if (count >= MAX) {
        printf("Inventory full!\n");
        return;
    }
    printf("Enter Product ID: ");
    scanf("%d", &inventory[count].id);
    printf("Enter Product Name: ");
    scanf("%s", inventory[count].name);
    printf("Enter Quantity: ");
    scanf("%d", &inventory[count].quantity);
    printf("Enter Price: ");
    scanf("%f", &inventory[count].price);
    count++;
    printf("Product added successfully.\n");
}

// Search a product
void searchProduct() {
    int id, found = 0;
    printf("Enter Product ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            printf("ID: %d\nName: %s\nQuantity: %d\nPrice: %.2f\n",
                   inventory[i].id, inventory[i].name,
                   inventory[i].quantity, inventory[i].price);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Product not found.\n");
}

// Delete a product
void deleteProduct() {
    int id, found = 0;
    printf("Enter Product ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < count; i++) {
        if (inventory[i].id == id) {
            for (int j = i; j < count - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            count--;
            found = 1;
            printf("Product deleted.\n");
            break;
        }
    }
    if (!found)
        printf("Product not found.\n");
}

// Main Menu
int main() {
    int choice;
    loadInventory();

    do {
        printf("\n=== Inventory Management ===\n");
        printf("1. Add Product\n2. Delete Product\n3. Search Product\n4. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            addProduct();
            break;
        case 2:
            deleteProduct();
            break;
        case 3:
            searchProduct();
            break;
        case 4:
            saveInventory();
            printf("Inventory saved. Exiting...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
