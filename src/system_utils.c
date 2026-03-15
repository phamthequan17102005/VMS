#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <termios.h>
#include "../include/inventory.h"

const char *FILE_PATH = "data/products.csv";
const char *BACKUP_PATH = "data/backup.csv";
const char *USER_FILE = "data/users.txt";

void clearScreen() { system("clear"); }

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    clearBuffer();
}

void getPassword(char *password) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; newt.c_lflag &= ~(ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    scanf("%19s", password); 
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
    clearBuffer();
}

int getSafeInt() {
    int value;
    while (scanf("%d", &value) != 1) {
        printf("[!] Error: Vui long nhap BANG SO: ");
        clearBuffer();
    }
    clearBuffer();
    return value;
}

float getSafeFloat() {
    float value;
    while (scanf("%f", &value) != 1) {
        printf("[!] Error: Vui long nhap BANG SO: ");
        clearBuffer();
    }
    clearBuffer();
    return value;
}

void registerViewer() {
    char user[20], pass[20];
    clearScreen();
    printf("--- REGISTER NEW VIEWER ACCOUNT ---\n");
    printf("Create Username (max 19 chars): "); scanf("%19s", user);
    clearBuffer();
    printf("Create Password (max 19 chars): "); getPassword(pass);

    FILE *file = fopen(USER_FILE, "a");
    if (!file) return;
    fprintf(file, "%s %s 3\n", user, pass);
    fclose(file);
    printf("\nAccount created successfully! Please login.\n");
    pauseScreen();
}

int loginSystem() {
    int choice;
    while (1) {
        clearScreen();
        printf("========================================\n");
        printf("      WAREHOUSE MANAGEMENT SYSTEM\n");
        printf("========================================\n");
        printf(" 1. Login to System\n");
        printf(" 2. Register New Account (Viewer Only)\n");
        printf(" 0. Exit System\n");
        printf("========================================\n");
        printf("Select action: "); choice = getSafeInt();

        if (choice == 0) exit(0);
        if (choice == 2) { registerViewer(); continue; }
        if (choice == 1) {
            char user[20], pass[20];
            printf("\nUsername: "); scanf("%19s", user);
            clearBuffer();
            printf("Password: "); getPassword(pass);

            if (strcmp(user, "admin") == 0 && strcmp(pass, "admin") == 0) return 1;
            if (strcmp(user, "staff") == 0 && strcmp(pass, "staff") == 0) return 2;

            FILE *file = fopen(USER_FILE, "r");
            if (file) {
                char f_user[20], f_pass[20]; int f_role;
                while (fscanf(file, "%19s %19s %d", f_user, f_pass, &f_role) == 3) {
                    if (strcmp(user, f_user) == 0 && strcmp(pass, f_pass) == 0) {
                        fclose(file); return f_role;
                    }
                }
                fclose(file);
            }
            printf("\nInvalid Credentials. Access Denied.\n");
            pauseScreen();
        }
    }
    return 0;
}

void saveToFile(Product *list, int count) {
    FILE *file = fopen(FILE_PATH, "w");
    if (!file) return;
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d,%.2f,%d\n", list[i].id, list[i].name, list[i].quantity, list[i].price, list[i].days_in_stock);
    }
    fclose(file);
}

void loadFromFile(Product **list, int *count, int *capacity) {
    FILE *file = fopen(FILE_PATH, "r");
    if (!file) return;
    Product p;
    while (fscanf(file, "%19[^,],%49[^,],%d,%f,%d\n", p.id, p.name, &p.quantity, &p.price, &p.days_in_stock) == 5) {
        if (*count >= *capacity) {
            *capacity = (*capacity == 0) ? 10 : (*capacity * 2);
            *list = realloc(*list, *capacity * sizeof(Product));
        }
        (*list)[*count] = p; (*count)++;
    }
    fclose(file);
}

void autoBackup(Product *list, int count) {
    clearScreen();
    int fd[2]; pipe(fd);
    pid_t pid = fork();
    if (pid == 0) {
        close(fd[0]);
        FILE *file = fopen(BACKUP_PATH, "w");
        if (file) {
            for (int i = 0; i < count; i++) fprintf(file, "%s,%s,%d,%.2f,%d\n", list[i].id, list[i].name, list[i].quantity, list[i].price, list[i].days_in_stock);
            fclose(file);
        }
        sleep(1);
        char msg[] = "Backup process completed successfully!";
        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
        exit(0);
    } else {
        close(fd[1]);
        char buffer[100];
        printf("[Parent Process] Triggering background backup...\n");
        read(fd[0], buffer, sizeof(buffer));
        printf("\n[Child Process Message]: %s\n", buffer);
        close(fd[0]);
        wait(NULL);
    }
}
