#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/inventory.h"

void addProduct(Product **list, int *count, int *capacity) {
    clearScreen();
    if (*count >= *capacity) {
        *capacity = (*capacity == 0) ? 5 : (*capacity * 2);
        *list = realloc(*list, *capacity * sizeof(Product));
    }
    printf("--- ADD NEW PRODUCT ---\n");
    
    while (1) {
        printf("ID (Letter/Number, max 19 chars): "); 
        scanf("%19s", (*list)[*count].id);
        clearBuffer(); 

        int isDuplicate = 0;
        for (int i = 0; i < *count; i++) {
            if (strcmp((*list)[i].id, (*list)[*count].id) == 0) {
                isDuplicate = 1; break;
            }
        }
        if (isDuplicate) printf("[!] Error: ID '%s' da ton tai! Vui long nhap ID khac.\n", (*list)[*count].id);
        else break;
    }

    printf("Name (max 49 chars): "); 
    scanf(" %49[^\n]", (*list)[*count].name);
    clearBuffer();
    
    while (1) {
        printf("Quantity: "); (*list)[*count].quantity = getSafeInt();
        if ((*list)[*count].quantity >= 0) break;
        printf("[!] Error: So luong khong duoc la so am!\n");
    }

    while (1) {
        printf("Price: "); (*list)[*count].price = getSafeFloat();
        if ((*list)[*count].price >= 0) break;
        printf("[!] Error: Gia tien khong duoc la so am!\n");
    }

    while (1) {
        printf("Days in stock: "); (*list)[*count].days_in_stock = getSafeInt();
        if ((*list)[*count].days_in_stock >= 0) break;
        printf("[!] Error: So ngay ton kho khong duoc la so am!\n");
    }
    
    (*count)++; saveToFile(*list, *count);
    printf("\nProduct saved successfully.\n");
}

void printList(Product *list, int count) {
    clearScreen();
    printf("--- INVENTORY LIST ---\n");
    if (count == 0) { printf("Inventory is empty.\n"); return; }
    printf("%-15s %-20s %-10s %-10s %-15s\n", "ID", "NAME", "QTY", "PRICE", "DAYS IN STOCK");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) printf("%-15s %-20s %-10d %-10.2f %-15d\n", list[i].id, list[i].name, list[i].quantity, list[i].price, list[i].days_in_stock);
}

void deleteProduct(Product *list, int *count) {
    clearScreen(); char del_id[20]; int found = 0;
    printf("--- DELETE PRODUCT ---\nEnter ID to delete: "); scanf("%19s", del_id);
    clearBuffer();
    for (int i = 0; i < *count; i++) {
        if (strcmp(list[i].id, del_id) == 0) {
            found = 1;
            for (int j = i; j < *count - 1; j++) list[j] = list[j + 1];
            (*count)--; saveToFile(list, *count);
            printf("\nProduct deleted successfully.\n"); break;
        }
    }
    if (!found) printf("\nProduct ID '%s' not found.\n", del_id);
}

void updateQuantity(Product *list, int count) {
    clearScreen(); char up_id[20]; int amount, found = 0;
    printf("--- UPDATE QUANTITY ---\nEnter ID: "); scanf("%19s", up_id);
    clearBuffer();
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].id, up_id) == 0) {
            found = 1;
            printf("Current Quantity: %d\n", list[i].quantity);
            printf("Enter amount to add/subtract: "); amount = getSafeInt();
            list[i].quantity += amount;
            if (list[i].quantity < 0) list[i].quantity = 0; 
            if (amount > 0) list[i].days_in_stock = 0; 
            saveToFile(list, count);
            printf("\nQuantity updated successfully. New Qty: %d\n", list[i].quantity); break;
        }
    }
    if (!found) printf("\nProduct ID '%s' not found.\n", up_id);
}

void searchProduct(Product *list, int count) {
    clearScreen(); char search_name[50]; int found = 0;
    printf("--- SEARCH PRODUCT ---\nEnter Name: "); scanf(" %49[^\n]", search_name);
    clearBuffer();
    printf("\n%-15s %-20s %-10s %-10s %-15s\n", "ID", "NAME", "QTY", "PRICE", "DAYS IN STOCK");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, search_name) != NULL) {
            printf("%-15s %-20s %-10d %-10.2f %-15d\n", list[i].id, list[i].name, list[i].quantity, list[i].price, list[i].days_in_stock);
            found = 1;
        }
    }
    if (!found) printf("No products found.\n");
}

void checkLowStock(Product *list, int count) {
    clearScreen(); int found = 0;
    printf("=================================================================\n");
    printf("                     INVENTORY WARNINGS\n");
    printf("=================================================================\n\n");
    for (int i = 0; i < count; i++) {
        int needs_warning = 0;
        if (list[i].quantity < 5) {
            printf("[!] LOW STOCK : '%s' (ID: %s) -> Only %d items remaining!\n", list[i].name, list[i].id, list[i].quantity);
            needs_warning = 1;
        }
        if (list[i].days_in_stock > 30) {
            printf("[!] OLD STOCK : '%s' (ID: %s) -> In stock for %d days!\n", list[i].name, list[i].id, list[i].days_in_stock);
            needs_warning = 1;
        }
        if (needs_warning) {
            printf("-----------------------------------------------------------------\n");
            found = 1;
        }
    }
    if (!found) printf("[OK] All products are well stocked and fresh.\n");
}
