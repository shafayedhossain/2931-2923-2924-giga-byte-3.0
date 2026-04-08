#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

void login();
void addProduct();
void viewStock();
void updateProduct(int type);
void processSale();
void salesReport();
void deleteProduct();

void login() {
    char pass[20];
    int i = 0;
    char ch;
    printf("\n--- SHOP MANAGEMENT ---\n");
    printf("Enter Password: ");
    while((ch = getch()) != 13) {
        if(ch == 8) {
            if(i > 0) { i--; printf("\b \b"); }
        } else {
            pass[i++] = ch;
            printf("*");
        }
    }
    pass[i] = '\0';
    if(strcmp(pass, "admin123") == 0) printf("\nLogin Success!\n");
    else { printf("\nWrong Password!\n"); login(); }
}

void addProduct() {
    FILE *fp = fopen("inventory.txt", "ab");
    struct Product p;
    printf("\nEnter ID: "); scanf("%d", &p.id);
    printf("Enter Name: "); scanf("%s", p.name);
    printf("Enter Price: "); scanf("%f", &p.price);
    printf("Enter Qty: "); scanf("%d", &p.quantity);
    fwrite(&p, sizeof(struct Product), 1, fp);
    fclose(fp);
    printf("\nAdded Successfully!\n");
}

void viewStock() {
    FILE *fp = fopen("inventory.txt", "rb");
    struct Product p;
    if(fp == NULL) { printf("\nEmpty!\n"); return; }
    printf("\nID\tName\tPrice\tQty\n");
    while(fread(&p, sizeof(struct Product), 1, fp)) {
        printf("%d\t%s\t%.2f\t%d\n", p.id, p.name, p.price, p.quantity);
    }
    fclose(fp);
}

void updateProduct(int type) {
    FILE *fp = fopen("inventory.txt", "rb+");
    struct Product p;
    int id, found = 0;
    if(fp == NULL) return;
    printf("\nEnter ID: "); scanf("%d", &id);
    while(fread(&p, sizeof(struct Product), 1, fp)) {
        if(p.id == id) {
            found = 1;
            if(type == 1) { printf("New Price: "); scanf("%f", &p.price); }
            else { int q; printf("Add Qty: "); scanf("%d", &q); p.quantity += q; }
            fseek(fp, -sizeof(struct Product), SEEK_CUR);
            fwrite(&p, sizeof(struct Product), 1, fp);
            break;
        }
    }
    fclose(fp);
    if(found) printf("\nUpdated!\n"); else printf("\nNot Found!\n");
}

void processSale() {
    FILE *fp = fopen("inventory.txt", "rb+");
    FILE *fs = fopen("sales_report.txt", "a");
    struct Product p;
    int id, qty, found = 0;
    printf("\nEnter ID to Sell: "); scanf("%d", &id);
    printf("Enter Quantity: "); scanf("%d", &qty);
    while(fread(&p, sizeof(struct Product), 1, fp)) {
        if(p.id == id) {
            found = 1;
            if(p.quantity >= qty) {
                p.quantity -= qty;
                fseek(fp, -sizeof(struct Product), SEEK_CUR);
                fwrite(&p, sizeof(struct Product), 1, fp);
                fprintf(fs, "ID:%d Name:%s Qty:%d Total:%.2f\n", p.id, p.name, qty, qty*p.price);
                printf("\nSale Done!\n");
            } else printf("\nOut of Stock!\n");
            break;
        }
    }
    fclose(fp); fclose(fs);
}

void salesReport() {
    FILE *fs = fopen("sales_report.txt", "r");
    char ch;
    if(fs == NULL) { printf("\nNo Record!\n"); return; }
    while((ch = fgetc(fs)) != EOF) printf("%c", ch);
    fclose(fs);
}

void deleteProduct() {
    FILE *fp = fopen("inventory.txt", "rb");
    FILE *ft = fopen("temp.txt", "wb");
    struct Product p;
    int id, found = 0;
    printf("\nEnter ID to Delete: "); scanf("%d", &id);
    while(fread(&p, sizeof(struct Product), 1, fp)) {
        if(p.id == id) found = 1;
        else fwrite(&p, sizeof(struct Product), 1, ft);
    }
    fclose(fp); fclose(ft);
    remove("inventory.txt"); rename("temp.txt", "inventory.txt");
    if(found) printf("\nDeleted!\n");
}

int main() {
    login();
    int choice;
    while(1) {
        printf("\n1.Add 2.View 3.Price 4.Restock 5.Sale 6.Report 7.Delete 0.Exit\nChoice: ");
        if(scanf("%d", &choice) != 1) { while(getchar() != '\n'); continue; }
        switch(choice) {
            case 1: addProduct(); break;
            case 2: viewStock(); break;
            case 3: updateProduct(1); break;
            case 4: updateProduct(2); break;
            case 5: processSale(); break;
            case 6: salesReport(); break;
            case 7: deleteProduct(); break;
            case 0: exit(0);
        }
    }
    return 0;
}
