/* ======================================================================
   shop.h  -  Shared header for "Retail Shop Inventory and Billing System"
   Contains: structures, union, shared (extern) variables, prototypes.
   ====================================================================== */
#ifndef SHOP_H
#define SHOP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PRODUCTS    100
#define MAX_CART        20
#define LOW_STOCK_LIMIT 5
#define INVENTORY_FILE  "inventory.dat"
#define SALES_FILE      "sales.txt"
#define INVOICE_FILE    "invoices.txt"

/* ---- UNION: alternative product identification (barcode OR QR text) ---- */
union ProductCode
{
    long barcode;       /* used when codeType == 1 */
    char qr[20];        /* used when codeType == 2 */
};

/* ---- STRUCTURES ---- */
struct Product
{
    int id;
    char name[30];
    float price;
    int qty;
    int codeType;               /* 1 = barcode, 2 = QR code */
    union ProductCode code;
};

struct Customer
{
    char name[30];
    char phone[15];
    int isMember;               /* 1 = loyalty member */
};

struct CartItem
{
    int productId;
    int qty;
    float amount;
};

struct Bill
{
    int invoiceNo;
    struct Customer cust;
    struct CartItem items[MAX_CART];    /* shopping cart (array) */
    int itemCount;
    float subtotal;
    float discount;
    float tax;
    float total;
};

/* ---- EXTERN: shared data (defined in main.c) ---- */
extern struct Product inventory[MAX_PRODUCTS];
extern int productCount;
extern float taxRate;           /* shared tax setting (percent) */

/* ---- Module 1 : Product Management (Member 1) ---- */
void addProduct(void);
void displayProducts(void);
void deleteProduct(void);
int  findIndexById(int id);
void printProduct(const struct Product *p);

/* ---- Module 2 : Stock and Search (Member 2) ---- */
void updateStock(void);
int  searchProduct(void);
void lowStockAlert(void);

/* ---- Module 3 : Cart and Billing (Member 3) ---- */
void newSale(void);
int  addToCart(struct Bill *b);
void calculateBill(struct Bill *b);

/* ---- Module 4 : Invoice (Member 4) ---- */
void generateInvoice(struct Bill *b);
void showInvoiceHistory(void);
int  nextInvoiceNumber(void);

/* ---- Module 5 : Files, Reports, Settings, Input helpers (Member 5) ---- */
void saveProducts(void);
void loadProducts(void);
void salesReport(void);
void setTaxRate(void);
int   readInt(void);
long  readLong(void);
float readFloat(void);
void  readString(char *buf, int size);

#endif
