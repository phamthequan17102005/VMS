#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/inventory.h"

const char *FILE_PATH = "data/products.csv";
const char *BACKUP_PATH = "data/backup.csv";

void clearScreen() {
    system("clear");
}

void pauseScreen() {
    printf("\nNhan Enter de tiep tuc...");
    while (getchar() != '\n');
    getchar();
}

int loginSystem() {
    char user[20], pass[20];
    clearScreen();
    printf("========================================\n");
    printf("     WAREHOUSE MANAGEMENT SYSTEM\n");
    printf("        Dev: Pham The Quan\n");
    printf("========================================\n");
    printf("Tai khoan: ");
    scanf("%s", user);
    printf("Mat khau: ");
    scanf("%s", pass);

    if (strcmp(user, "admin") == 0 && strcmp(pass, "123") == 0) {
        return 1;
    }
    return 0;
}

void saveToFile(Product *list, int count) {
    FILE *file = fopen(FILE_PATH, "w");
    if (!file) {
        perror("Error");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d,%.2f\n", list[i].id, list[i].name, list[i].quantity, list[i].price);
    }
    fclose(file);
}

void loadFromFile(Product **list, int *count, int *capacity) {
    FILE *file = fopen(FILE_PATH, "r");
    if (!file) return;

    Product p;
    while (fscanf(file, "%d,%[^,],%d,%f\n", &p.id, p.name, &p.quantity, &p.price) == 4) {
        if (*count >= *capacity) {
            *capacity = (*capacity == 0) ? 10 : (*capacity * 2);
            *list = realloc(*list, *capacity * sizeof(Product));
        }
        (*list)[*count] = p;
        (*count)++;
    }
    fclose(file);
}

void addProduct(Product **list, int *count, int *capacity) {
    clearScreen();
    if (*count >= *capacity) {
        *capacity = (*capacity == 0) ? 5 : (*capacity * 2);
        *list = realloc(*list, *capacity * sizeof(Product));
        if (!*list) {
            perror("Error");
            exit(1);
        }
    }

    printf("--- THEM SAN PHAM ---\n");
    printf("ID: ");
    scanf("%d", &(*list)[*count].id);
    printf("Ten SP: ");
    scanf(" %[^\n]s", (*list)[*count].name);
    printf("So luong: ");
    scanf("%d", &(*list)[*count].quantity);
    printf("Gia: ");
    scanf("%f", &(*list)[*count].price);

    (*count)++;
    saveToFile(*list, *count);
    printf("\nDa luu vao co so du lieu!\n");
}

void printList(Product *list, int count) {
    clearScreen();
    printf("--- DANH SACH SAN PHAM ---\n");
    if (count == 0) {
        printf("Kho hang trong.\n");
        return;
    }
    printf("%-5s %-20s %-10s %-10s\n", "ID", "TEN", "SL", "GIA");
    printf("------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-10d %-10.2f\n", list[i].id, list[i].name, list[i].quantity, list[i].price);
    }
}

void deleteProduct(Product *list, int *count) {
    clearScreen();
    int del_id, found = 0;
    printf("--- XOA SAN PHAM ---\nNhap ID can xoa: ");
    scanf("%d", &del_id);

    for (int i = 0; i < *count; i++) {
        if (list[i].id == del_id) {
            found = 1;
            for (int j = i; j < *count - 1; j++) {
                list[j] = list[j + 1];
            }
            (*count)--;
            saveToFile(list, *count);
            printf("\nDa xoa thanh cong!\n");
            break;
        }
    }
    if (!found) {
        printf("\nKhong tim thay ID %d\n", del_id);
    }
}

void autoBackup(Product *list, int count) {
    clearScreen();
    int fd[2];
    if (pipe(fd) == -1) {
        perror("Pipe error");
        return;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork error");
        return;
    }

    if (pid == 0) {
        close(fd[0]);
        FILE *file = fopen(BACKUP_PATH, "w");
        if (file) {
            for (int i = 0; i < count; i++) {
                fprintf(file, "%d,%s,%d,%.2f\n", list[i].id, list[i].name, list[i].quantity, list[i].price);
            }
            fclose(file);
        }
        sleep(2);
        char msg[] = "He thong da sao luu ngam thanh cong vao backup.csv!";
        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
        exit(0);
    } else {
        close(fd[1]);
        char buffer[100];
        printf("Dang chay sao luu da tien trinh (Fork)...\n");
        read(fd[0], buffer, sizeof(buffer));
        printf("\nThong bao: %s\n", buffer);
        close(fd[0]);
        wait(NULL);
    }
}
