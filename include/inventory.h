#ifndef INVENTORY_H
#define INVENTORY_H

typedef struct {
    char id[20];      
    char name[50];    
    int quantity;
    float price;
    int days_in_stock; 
} Product;

void clearScreen();
void pauseScreen();
void clearBuffer(); 

int getSafeInt();
float getSafeFloat();
void getPassword(char *password);
int loginSystem();

void loadFromFile(Product **list, int *count, int *capacity);
void saveToFile(Product *list, int count);
void autoBackup(Product *list, int count);

void addProduct(Product **list, int *count, int *capacity);
void printList(Product *list, int count);
void deleteProduct(Product *list, int *count);
void updateQuantity(Product *list, int count);
void searchProduct(Product *list, int count);
void checkLowStock(Product *list, int count);

#endif
