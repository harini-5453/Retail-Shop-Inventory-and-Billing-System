/* ======================================================================
   RETAIL SHOP INVENTORY AND BILLING SYSTEM  (Project 8)
   Course : C Programming Mini Project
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

/* ---- EXTERN: shared data (defined in main section) ---- */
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

/* ======================================================================
   MODULE 1 : PRODUCT MANAGEMENT            (Member 1)
   Functions: addProduct(), displayProducts(), deleteProduct(),
              findIndexById(), printProduct()
   Concepts : arrays, structures, union, pointers, functions
   ====================================================================== */

/* Returns index of product with given id, or -1 if not found */
int findIndexById(int id)
{
    int i;
    for (i = 0; i < productCount; i++)
    {
        if (inventory[i].id == id)
            return i;
    }
    return -1;
}

/* Prints one product row. Product is passed by POINTER. */
void printProduct(const struct Product *p)
{
    printf("%-5d %-22s %9.2f %6d   ", p->id, p->name, p->price, p->qty);
    if (p->codeType == 1)
        printf("BAR:%ld\n", p->code.barcode);      /* union member 1 */
    else
        printf("QR:%s\n", p->code.qr);             /* union member 2 */
}

void addProduct(void)
{
    struct Product p;

    if (productCount >= MAX_PRODUCTS)
    {
        printf("Inventory is full!\n");
        return;
    }

    printf("\n--- ADD NEW PRODUCT ---\n");
    printf("Enter product ID (number): ");
    p.id = readInt();
    if (p.id <= 0)
    {
        printf("Invalid ID. ID must be a positive number.\n");
        return;
    }
    if (findIndexById(p.id) != -1)
    {
        printf("A product with this ID already exists!\n");
        return;
    }

    printf("Enter product name: ");
    readString(p.name, sizeof(p.name));
    if (p.name[0] == '\0')
    {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter price: ");
    p.price = readFloat();
    if (p.price < 0)
    {
        printf("Price cannot be negative.\n");
        return;
    }

    printf("Enter quantity in stock: ");
    p.qty = readInt();
    if (p.qty < 0)
    {
        printf("Quantity cannot be negative.\n");
        return;
    }

    memset(&p.code, 0, sizeof(p.code));
    printf("Identification type (1 = Barcode, 2 = QR code): ");
    p.codeType = readInt();
    if (p.codeType == 1)
    {
        printf("Enter barcode number: ");
        p.code.barcode = readLong();
    }
    else
    {
        p.codeType = 2;
        printf("Enter QR code text (max 19 chars): ");
        readString(p.code.qr, sizeof(p.code.qr));
    }

    inventory[productCount] = p;
    productCount++;
    saveProducts();
    printf("Product added successfully.\n");
}

void displayProducts(void)
{
    int i;

    printf("\n--- PRODUCT LIST ---\n");
    if (productCount == 0)
    {
        printf("No products in inventory.\n");
        return;
    }
    printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < productCount; i++)
        printProduct(&inventory[i]);
}

void deleteProduct(void)
{
    int id, idx, i;

    printf("\n--- DELETE PRODUCT ---\n");
    printf("Enter product ID to delete: ");
    id = readInt();
    idx = findIndexById(id);
    if (idx == -1)
    {
        printf("Product not found.\n");
        return;
    }
    for (i = idx; i < productCount - 1; i++)
        inventory[i] = inventory[i + 1];
    productCount--;
    saveProducts();
    printf("Product deleted.\n");
}

/* ======================================================================
   MODULE 2 : STOCK UPDATE AND SEARCH       (Member 2)
   Functions: updateStock(), searchProduct(), lowStockAlert()
   Concepts : pointers, register storage class, strings, union search
   UNIQUE FEATURE: Low-stock alert (items at or below LOW_STOCK_LIMIT)
   ====================================================================== */

/* Case-insensitive "text contains key" check (helper, local to this file) */
static int containsIgnoreCase(const char *text, const char *key)
{
    char a[40];
    char b[40];
    int i;

    for (i = 0; i < 39 && text[i] != '\0'; i++)
        a[i] = (char)tolower((unsigned char)text[i]);
    a[i] = '\0';
    for (i = 0; i < 39 && key[i] != '\0'; i++)
        b[i] = (char)tolower((unsigned char)key[i]);
    b[i] = '\0';

    return strstr(a, b) != NULL;
}

void updateStock(void)
{
    int id, idx, choice, amount;
    struct Product *p;          /* pointer to the product being updated */

    printf("\n--- UPDATE STOCK ---\n");
    printf("Enter product ID: ");
    id = readInt();
    idx = findIndexById(id);
    if (idx == -1)
    {
        printf("Product not found.\n");
        return;
    }

    p = &inventory[idx];
    printf("Product: %s   Current stock: %d\n", p->name, p->qty);
    printf("1. Add stock (new purchase)\n2. Remove stock (damaged/expired)\nChoice: ");
    choice = readInt();
    printf("Enter quantity: ");
    amount = readInt();

    if (amount <= 0)
    {
        printf("Quantity must be greater than zero.\n");
        return;
    }

    if (choice == 1)
    {
        p->qty += amount;
    }
    else if (choice == 2)
    {
        if (amount > p->qty)
        {
            printf("Cannot remove more than available stock.\n");
            return;
        }
        p->qty -= amount;
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    saveProducts();
    printf("Stock updated. New stock of %s = %d\n", p->name, p->qty);
}

/* Searches by ID / name / barcode-or-QR. Uses a REGISTER loop counter.
   Returns index of first match, or -1 if nothing found. */
int searchProduct(void)
{
    register int i;             /* register storage class for fast searching */
    int found = -1;
    int choice, id, matches = 0;
    long bc;
    char key[30];

    printf("\n--- SEARCH PRODUCT ---\n");
    printf("1. By ID\n2. By name\n3. By barcode / QR code\nChoice: ");
    choice = readInt();

    if (choice == 1)
    {
        printf("Enter ID: ");
        id = readInt();
        for (i = 0; i < productCount; i++)
        {
            if (inventory[i].id == id)
            {
                printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
                printProduct(&inventory[i]);
                return i;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter name (or part of name): ");
        readString(key, sizeof(key));
        if (key[0] == '\0')
        {
            printf("Nothing entered.\n");
            return -1;
        }
        for (i = 0; i < productCount; i++)
        {
            if (containsIgnoreCase(inventory[i].name, key))
            {
                if (matches == 0)
                {
                    printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
                    found = i;
                }
                printProduct(&inventory[i]);
                matches++;
            }
        }
        if (matches > 0)
            return found;
    }
    else if (choice == 3)
    {
        printf("1. Barcode number   2. QR text\nType: ");
        choice = readInt();
        if (choice == 1)
        {
            printf("Enter barcode: ");
            bc = readLong();
            for (i = 0; i < productCount; i++)
            {
                if (inventory[i].codeType == 1 && inventory[i].code.barcode == bc)
                {
                    printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
                    printProduct(&inventory[i]);
                    return i;
                }
            }
        }
        else
        {
            printf("Enter QR text: ");
            readString(key, sizeof(key));
            for (i = 0; i < productCount; i++)
            {
                if (inventory[i].codeType == 2 && strcmp(inventory[i].code.qr, key) == 0)
                {
                    printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
                    printProduct(&inventory[i]);
                    return i;
                }
            }
        }
    }
    else
    {
        printf("Invalid choice.\n");
        return -1;
    }

    printf("No matching product found.\n");
    return -1;
}

void lowStockAlert(void)
{
    int i, count = 0;

    printf("\n--- LOW STOCK ALERT (stock <= %d) ---\n", LOW_STOCK_LIMIT);
    for (i = 0; i < productCount; i++)
    {
        if (inventory[i].qty <= LOW_STOCK_LIMIT)
        {
            if (count == 0)
                printf("%-5s %-22s %9s %6s   %s\n", "ID", "NAME", "PRICE", "QTY", "CODE");
            printProduct(&inventory[i]);
            count++;
        }
    }
    if (count == 0)
        printf("All products have sufficient stock.\n");
    else
        printf("%d product(s) need restocking!\n", count);
}

/* ======================================================================
   MODULE 3 : SHOPPING CART AND BILLING     (Member 3)
   Functions: newSale(), addToCart(), calculateBill()
   Concepts : arrays (cart), structures (Customer, Bill), pointers,
              auto storage class, extern taxRate
   UNIQUE FEATURE: Smart discount
        subtotal >= 1000 -> 5%,  subtotal >= 2000 -> 10%,
        plus extra 2% for loyalty members.
   ====================================================================== */

/* Replaces '|' with space (pointer walk) so file records never break */
static void removeBar(char *s)
{
    while (*s != '\0')
    {
        if (*s == '|')
            *s = ' ';
        s++;
    }
}

/* Adds one item to the cart (cart is passed by POINTER).
   Returns: 0 = finished/cart full, 1 = item added, -1 = error (try again) */
int addToCart(struct Bill *b)
{
    int id, idx, qty, i;
    int slot = -1;
    int inCart = 0;

    printf("Enter product ID to buy (0 to finish): ");
    id = readInt();
    if (id == 0)
        return 0;

    idx = findIndexById(id);
    if (idx == -1)
    {
        printf("Product not found.\n");
        return -1;
    }

    printf("Selected: %s  (Rs %.2f, stock %d)\n",
           inventory[idx].name, inventory[idx].price, inventory[idx].qty);
    printf("Enter quantity: ");
    qty = readInt();
    if (qty <= 0)
    {
        printf("Invalid quantity.\n");
        return -1;
    }

    for (i = 0; i < b->itemCount; i++)
    {
        if (b->items[i].productId == id)
        {
            slot = i;
            inCart = b->items[i].qty;
            break;
        }
    }

    if (qty + inCart > inventory[idx].qty)
    {
        printf("Not enough stock! Available: %d, already in cart: %d\n",
               inventory[idx].qty, inCart);
        return -1;
    }

    if (slot == -1)
    {
        if (b->itemCount >= MAX_CART)
        {
            printf("Cart is full (max %d items).\n", MAX_CART);
            return 0;
        }
        slot = b->itemCount;
        b->items[slot].productId = id;
        b->items[slot].qty = 0;
        b->itemCount++;
    }

    b->items[slot].qty += qty;
    b->items[slot].amount = b->items[slot].qty * inventory[idx].price;
    printf("Added to cart.\n");
    return 1;
}

/* Calculates subtotal, discount, tax and total. Uses AUTO variables. */
void calculateBill(struct Bill *b)
{
    auto float sub = 0.0f;
    auto float rate = 0.0f;
    auto float disc = 0.0f;
    auto float tx = 0.0f;
    auto int i;
    auto int idx;

    for (i = 0; i < b->itemCount; i++)
    {
        idx = findIndexById(b->items[i].productId);
        if (idx != -1)
        {
            b->items[i].amount = b->items[i].qty * inventory[idx].price;
            sub += b->items[i].amount;
        }
    }

    if (sub >= 2000.0f)
        rate = 10.0f;
    else if (sub >= 1000.0f)
        rate = 5.0f;

    if (b->cust.isMember)
        rate += 2.0f;

    disc = sub * rate / 100.0f;
    tx = (sub - disc) * taxRate / 100.0f;      /* taxRate is EXTERN */

    b->subtotal = sub;
    b->discount = disc;
    b->tax = tx;
    b->total = sub - disc + tx;
}

void newSale(void)
{
    struct Bill bill;
    char ans[10];
    int i, idx, r;

    printf("\n--- NEW SALE ---\n");
    if (productCount == 0)
    {
        printf("No products available. Add products first.\n");
        return;
    }

    memset(&bill, 0, sizeof(bill));

    printf("Customer name: ");
    readString(bill.cust.name, sizeof(bill.cust.name));
    if (bill.cust.name[0] == '\0')
        strcpy(bill.cust.name, "Walk-in");
    removeBar(bill.cust.name);

    printf("Customer phone: ");
    readString(bill.cust.phone, sizeof(bill.cust.phone));
    removeBar(bill.cust.phone);

    printf("Loyalty member? (y/n): ");
    readString(ans, sizeof(ans));
    bill.cust.isMember = (ans[0] == 'y' || ans[0] == 'Y');

    displayProducts();
    printf("\n");
    do
    {
        r = addToCart(&bill);
    } while (r != 0);

    if (bill.itemCount == 0)
    {
        printf("Cart is empty. Sale cancelled.\n");
        return;
    }

    calculateBill(&bill);
    printf("\nSubtotal: %.2f   Discount: %.2f   Tax: %.2f\n",
           bill.subtotal, bill.discount, bill.tax);
    printf("TOTAL PAYABLE: Rs %.2f\n", bill.total);
    printf("Confirm and print invoice? (y/n): ");
    readString(ans, sizeof(ans));
    if (ans[0] != 'y' && ans[0] != 'Y')
    {
        printf("Sale cancelled.\n");
        return;
    }

    /* reduce stock */
    for (i = 0; i < bill.itemCount; i++)
    {
        idx = findIndexById(bill.items[i].productId);
        if (idx != -1)
            inventory[idx].qty -= bill.items[i].qty;
    }

    generateInvoice(&bill);
    saveProducts();

    /* warn about items that are now low on stock */
    for (i = 0; i < bill.itemCount; i++)
    {
        idx = findIndexById(bill.items[i].productId);
        if (idx != -1 && inventory[idx].qty <= LOW_STOCK_LIMIT)
            printf("ALERT: '%s' is low on stock (%d left)!\n",
                   inventory[idx].name, inventory[idx].qty);
    }
}

/* ======================================================================
   MODULE 4 : INVOICE GENERATION            (Member 4)
   Functions: generateInvoice(), showInvoiceHistory(), nextInvoiceNumber()
   Concepts : file pointers, static storage class (invoice count),
              pointers, structures
   ====================================================================== */

/* Gives next invoice number. The count is kept in a STATIC variable so it
   remembers its value between calls. On first call it reads sales.txt so
   numbers continue after the program is restarted. */
int nextInvoiceNumber(void)
{
    static int invoiceCount = 0;    /* STATIC: retained between calls */
    static int loaded = 0;
    FILE *fp;
    char line[200];
    int n;

    if (!loaded)
    {
        fp = fopen(SALES_FILE, "r");
        if (fp != NULL)
        {
            while (fgets(line, sizeof(line), fp) != NULL)
            {
                if (sscanf(line, "%d", &n) == 1 && n > invoiceCount)
                    invoiceCount = n;
            }
            fclose(fp);
        }
        loaded = 1;
    }

    invoiceCount++;
    return invoiceCount;
}

/* Writes the invoice to any stream (screen or file) */
static void writeInvoice(FILE *fp, const struct Bill *b, const char *date)
{
    int i, idx;
    const char *pname;
    float price;

    fprintf(fp, "\n==================================================\n");
    fprintf(fp, "           RETAIL SHOP  -  TAX INVOICE\n");
    fprintf(fp, "==================================================\n");
    fprintf(fp, "Invoice No : %d\n", b->invoiceNo);
    fprintf(fp, "Date       : %s\n", date);
    fprintf(fp, "Customer   : %s", b->cust.name);
    if (b->cust.isMember)
        fprintf(fp, "  (Loyalty Member)");
    fprintf(fp, "\nPhone      : %s\n", b->cust.phone);
    fprintf(fp, "--------------------------------------------------\n");
    fprintf(fp, "%-20s %5s %9s %10s\n", "Item", "Qty", "Price", "Amount");
    fprintf(fp, "--------------------------------------------------\n");

    for (i = 0; i < b->itemCount; i++)
    {
        idx = findIndexById(b->items[i].productId);
        if (idx != -1)
        {
            pname = inventory[idx].name;
            price = inventory[idx].price;
        }
        else
        {
            pname = "Unknown";
            price = 0.0f;
        }
        fprintf(fp, "%-20.20s %5d %9.2f %10.2f\n",
                pname, b->items[i].qty, price, b->items[i].amount);
    }

    fprintf(fp, "--------------------------------------------------\n");
    fprintf(fp, "%-37s %10.2f\n", "Subtotal:", b->subtotal);
    fprintf(fp, "%-37s %10.2f\n", "Discount:", b->discount);
    fprintf(fp, "Tax (%.1f%%):%*s %10.2f\n", taxRate, 24, "", b->tax);
    fprintf(fp, "%-37s %10.2f\n", "GRAND TOTAL (Rs):", b->total);
    fprintf(fp, "==================================================\n");
    fprintf(fp, "        Thank you! Please visit again.\n");
}

void generateInvoice(struct Bill *b)
{
    FILE *fp;
    char date[30];
    time_t now;

    now = time(NULL);
    strftime(date, sizeof(date), "%d-%m-%Y %H:%M", localtime(&now));
    b->invoiceNo = nextInvoiceNumber();

    /* show on screen */
    writeInvoice(stdout, b, date);

    /* save full invoice text */
    fp = fopen(INVOICE_FILE, "a");
    if (fp != NULL)
    {
        writeInvoice(fp, b, date);
        fclose(fp);
    }
    else
    {
        printf("Warning: could not write %s\n", INVOICE_FILE);
    }

    /* save one-line sales transaction (used by sales report) */
    fp = fopen(SALES_FILE, "a");
    if (fp != NULL)
    {
        fprintf(fp, "%d|%s|%s|%.2f|%.2f|%.2f|%.2f\n",
                b->invoiceNo, date, b->cust.name,
                b->subtotal, b->discount, b->tax, b->total);
        fclose(fp);
    }
    else
    {
        printf("Warning: could not write %s\n", SALES_FILE);
    }
}

void showInvoiceHistory(void)
{
    FILE *fp;
    char line[200];

    printf("\n--- INVOICE HISTORY ---\n");
    fp = fopen(INVOICE_FILE, "r");
    if (fp == NULL)
    {
        printf("No invoices generated yet.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL)
        fputs(line, stdout);
    fclose(fp);
}

/* ======================================================================
   MODULE 5 : FILE HANDLING, REPORTS, SETTINGS, INPUT HELPERS  (Member 5)
   Functions: saveProducts(), loadProducts(), salesReport(), setTaxRate(),
              readInt(), readLong(), readFloat(), readString()
   Concepts : file pointers (binary + text files), extern taxRate,
              pointers, safe input handling
   ====================================================================== */

/* ---------- Input helpers (avoid scanf problems) ---------- */
void readString(char *buf, int size)
{
    size_t len;
    int c;

    if (fgets(buf, size, stdin) == NULL)
    {
        buf[0] = '\0';
        return;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
    {
        buf[len - 1] = '\0';
    }
    else
    {
        /* line was longer than the buffer: discard the rest */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

int readInt(void)
{
    char buf[60];
    int v;

    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return 0;
        if (sscanf(buf, "%d", &v) == 1)
            return v;
        printf("Invalid number, try again: ");
    }
}

long readLong(void)
{
    char buf[60];
    long v;

    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return 0;
        if (sscanf(buf, "%ld", &v) == 1)
            return v;
        printf("Invalid number, try again: ");
    }
}

float readFloat(void)
{
    char buf[60];
    float v;

    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return 0.0f;
        if (sscanf(buf, "%f", &v) == 1)
            return v;
        printf("Invalid number, try again: ");
    }
}

/* ---------- Binary file: inventory + tax rate ---------- */
void saveProducts(void)
{
    FILE *fp;

    fp = fopen(INVENTORY_FILE, "wb");
    if (fp == NULL)
    {
        printf("Error: cannot save inventory file!\n");
        return;
    }
    fwrite(&productCount, sizeof(int), 1, fp);
    fwrite(&taxRate, sizeof(float), 1, fp);
    if (productCount > 0)
        fwrite(inventory, sizeof(struct Product), (size_t)productCount, fp);
    fclose(fp);
}

void loadProducts(void)
{
    FILE *fp;
    int count = 0;
    float rate = 0.0f;

    fp = fopen(INVENTORY_FILE, "rb");
    if (fp == NULL)
    {
        productCount = 0;       /* first run: no file yet */
        return;
    }

    if (fread(&count, sizeof(int), 1, fp) != 1 ||
        fread(&rate, sizeof(float), 1, fp) != 1 ||
        count < 0 || count > MAX_PRODUCTS)
    {
        printf("Inventory file is damaged. Starting with empty inventory.\n");
        productCount = 0;
        fclose(fp);
        return;
    }

    if (count > 0 &&
        fread(inventory, sizeof(struct Product), (size_t)count, fp) != (size_t)count)
    {
        printf("Inventory file is incomplete. Starting with empty inventory.\n");
        productCount = 0;
        fclose(fp);
        return;
    }

    productCount = count;
    if (rate >= 0.0f && rate <= 100.0f)
        taxRate = rate;
    fclose(fp);
}

/* ---------- Sales report (reads sales.txt) ---------- */
void salesReport(void)
{
    FILE *fp;
    char line[200];
    char date[30];
    char name[30];
    int inv, count = 0, i;
    float sub, disc, tx, tot;
    float sumSub = 0, sumDisc = 0, sumTax = 0, sumTotal = 0;
    float stockValue = 0;

    printf("\n--- SALES REPORT ---\n");
    fp = fopen(SALES_FILE, "r");
    if (fp == NULL)
    {
        printf("No sales recorded yet.\n");
    }
    else
    {
        printf("%-4s %-17s %-14s %9s %8s %8s %10s\n",
               "Inv", "Date", "Customer", "Subtotal", "Disc", "Tax", "Total");
        printf("---------------------------------------------------------------------------\n");
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            if (sscanf(line, "%d|%29[^|]|%29[^|]|%f|%f|%f|%f",
                       &inv, date, name, &sub, &disc, &tx, &tot) == 7)
            {
                printf("%-4d %-17s %-14.14s %9.2f %8.2f %8.2f %10.2f\n",
                       inv, date, name, sub, disc, tx, tot);
                sumSub += sub;
                sumDisc += disc;
                sumTax += tx;
                sumTotal += tot;
                count++;
            }
        }
        fclose(fp);
        printf("---------------------------------------------------------------------------\n");
        printf("Total invoices : %d\n", count);
        printf("Total sales    : Rs %.2f\n", sumTotal);
        printf("Discount given : Rs %.2f\n", sumDisc);
        printf("Tax collected  : Rs %.2f\n", sumTax);
        if (count > 0)
            printf("Average bill   : Rs %.2f\n", sumTotal / count);
    }

    for (i = 0; i < productCount; i++)
        stockValue += inventory[i].price * inventory[i].qty;
    printf("Current stock value in shop: Rs %.2f\n", stockValue);
}

/* ---------- Tax setting (extern variable shared by all modules) ---------- */
void setTaxRate(void)
{
    float r;

    printf("\nCurrent tax rate: %.2f%%\n", taxRate);
    printf("Enter new tax rate (0 - 100): ");
    r = readFloat();
    if (r < 0.0f || r > 100.0f)
    {
        printf("Invalid rate. Tax rate not changed.\n");
        return;
    }
    taxRate = r;
    saveProducts();
    printf("Tax rate updated to %.2f%%\n", taxRate);
}

/* ======================================================================
   MAIN : Main menu + definitions of shared (extern) variables
   ====================================================================== */

/* Definitions of the variables declared 'extern' above */
struct Product inventory[MAX_PRODUCTS];
int productCount = 0;
float taxRate = 5.0f;           /* default tax = 5% */

int main(void)
{
    int choice;

    loadProducts();

    do
    {
        printf("\n==========================================\n");
        printf("   RETAIL SHOP INVENTORY & BILLING SYSTEM\n");
        printf("==========================================\n");
        printf(" 1. Add product\n");
        printf(" 2. View all products\n");
        printf(" 3. Update stock\n");
        printf(" 4. Search product\n");
        printf(" 5. Low stock alert\n");
        printf(" 6. New sale (billing + invoice)\n");
        printf(" 7. Sales report\n");
        printf(" 8. View invoice history\n");
        printf(" 9. Set tax rate\n");
        printf("10. Delete product\n");
        printf(" 0. Exit\n");
        printf("Enter your choice: ");
        choice = readInt();

        switch (choice)
        {
            case 1:  addProduct();          break;
            case 2:  displayProducts();     break;
            case 3:  updateStock();         break;
            case 4:  searchProduct();       break;
            case 5:  lowStockAlert();       break;
            case 6:  newSale();             break;
            case 7:  salesReport();         break;
            case 8:  showInvoiceHistory();  break;
            case 9:  setTaxRate();          break;
            case 10: deleteProduct();       break;
            case 0:  printf("Data saved. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    saveProducts();
    printf("\nPress Enter to close...");
    getchar();
    return 0;
}
