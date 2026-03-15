#include <stdio.h>
#include <stdlib.h>
#include "../include/inventory.h"

// ==========================================
// 1. MENU DÀNH RIÊNG CHO ADMIN (TOÀN QUYỀN)
// ==========================================
void adminMenu(Product **list, int *count, int *capacity) {
    int choice;
    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("       MAIN MENU [Role: ADMIN]\n");
        printf("========================================\n");
        printf(" 1. View Inventory List\n");
        printf(" 2. Search Product\n");
        printf(" 3. Check Low/Old Stock Warning\n");
        printf(" 4. Update Stock Quantity (Import/Export)\n");
        printf(" 5. Add New Product\n");
        printf(" 6. Delete Product\n");
        printf(" 7. System Auto Backup (Fork/Pipe)\n");
        printf(" 0. Logout & Exit\n");
        printf("========================================\n");
        printf("Select action: "); 
        choice = getSafeInt(); // Đã chốt chặn lỗi Enter ở đây!

        switch (choice) {
            case 1: printList(*list, *count); pauseScreen(); break;
            case 2: searchProduct(*list, *count); pauseScreen(); break;
            case 3: checkLowStock(*list, *count); pauseScreen(); break;
            case 4: updateQuantity(*list, *count); pauseScreen(); break;
            case 5: addProduct(list, count, capacity); pauseScreen(); break;
            case 6: deleteProduct(*list, count); pauseScreen(); break;
            case 7: autoBackup(*list, *count); pauseScreen(); break;
            case 0: return;
            default: printf("\nInvalid option.\n"); pauseScreen();
        }
    }
}

// ==========================================
// 2. MENU DÀNH RIÊNG CHO STAFF (THỦ KHO)
// ==========================================
void staffMenu(Product **list, int *count) {
    int choice;
    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("       MAIN MENU [Role: STAFF]\n");
        printf("========================================\n");
        printf(" 1. View Inventory List\n");
        printf(" 2. Search Product\n");
        printf(" 3. Check Low/Old Stock Warning\n");
        printf(" 4. Update Stock Quantity (Import/Export)\n");
        printf(" 0. Logout & Exit\n");
        printf("========================================\n");
        printf("Select action: "); 
        choice = getSafeInt(); // Đã chốt chặn lỗi Enter ở đây!

        switch (choice) {
            case 1: printList(*list, *count); pauseScreen(); break;
            case 2: searchProduct(*list, *count); pauseScreen(); break;
            case 3: checkLowStock(*list, *count); pauseScreen(); break;
            case 4: updateQuantity(*list, *count); pauseScreen(); break;
            case 0: return;
            default: printf("\nInvalid option.\n"); pauseScreen();
        }
    }
}

// ==========================================
// 3. MENU DÀNH RIÊNG CHO VIEWER (KHÁCH XEM)
// ==========================================
void viewerMenu(Product **list, int *count) {
    int choice;
    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("       MAIN MENU [Role: VIEWER]\n");
        printf("========================================\n");
        printf(" 1. View Inventory List\n");
        printf(" 2. Search Product\n");
        printf(" 0. Logout & Exit\n");
        printf("========================================\n");
        printf("Select action: "); 
        choice = getSafeInt(); // Đã chốt chặn lỗi Enter ở đây!

        switch (choice) {
            case 1: printList(*list, *count); pauseScreen(); break;
            case 2: searchProduct(*list, *count); pauseScreen(); break;
            case 0: return;
            default: printf("\nInvalid option.\n"); pauseScreen();
        }
    }
}

// ==========================================
// BỘ ĐIỀU HƯỚNG CHÍNH MỘT CHIỀU (ROUTER)
// ==========================================
int main() {
    int role = loginSystem();
    if (role == 0) return 0;

    Product *list = NULL;
    int count = 0, capacity = 0;
    
    loadFromFile(&list, &count, &capacity);

    if (role == 1) {
        adminMenu(&list, &count, &capacity);
    } else if (role == 2) {
        staffMenu(&list, &count);
    } else if (role == 3) {
        viewerMenu(&list, &count);
    }

    free(list);
    clearScreen();
    printf("\nSystem closed safely. Goodbye!\n\n");
    return 0;
}
