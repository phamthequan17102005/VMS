#include <stdio.h>
#include <stdlib.h>
#include "../include/inventory.h"

int main() {
    if (!loginSystem()) {
        printf("\nSai thong tin dang nhap. He thong tu dong dong.\n");
        return 0;
    }

    Product *list = NULL;
    int count = 0, capacity = 0, choice;

    loadFromFile(&list, &count, &capacity);

    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("          HE THONG KHO HANG\n");
        printf("========================================\n");
        printf(" 1. Nhap hang vao kho\n");
        printf(" 2. Xem danh sach ton kho\n");
        printf(" 3. Xuat/Xoa hang\n");
        printf(" 4. Sao luu an toan (Tien trinh ngam)\n");
        printf(" 0. Dong ung dung\n");
        printf("========================================\n");
        printf("Chon lenh: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct(&list, &count, &capacity);
                pauseScreen();
                break;
            case 2:
                printList(list, count);
                pauseScreen();
                break;
            case 3:
                deleteProduct(list, &count);
                pauseScreen();
                break;
            case 4:
                autoBackup(list, count);
                pauseScreen();
                break;
            case 0:
                free(list);
                clearScreen();
                printf("\nDa dong ung dung. Tam biet!\n\n");
                return 0;
            default:
                printf("\nLenh khong hop le.\n");
                pauseScreen();
        }
    }
}
