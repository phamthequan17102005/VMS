#ifndef INVENTORY_H
#define INVENTORY_H

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

int loginSystem();
void clearScreen();
void pauseScreen();
void loadFromFile(Product **list, int *count, int *capacity);
void saveToFile(Product *list, int count);
void addProduct(Product **list, int *count, int *capacity);
void printList(Product *list, int count);
void deleteProduct(Product *list, int *count);
void autoBackup(Product *list, int count);

#endif
