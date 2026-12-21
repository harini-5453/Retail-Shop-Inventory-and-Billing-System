/* ======================================================================
   MODULE 2 : STOCK UPDATE AND SEARCH       
   Functions: updateStock(), searchProduct(), lowStockAlert()
   Concepts : pointers, register storage class, strings, union search
   UNIQUE FEATURE: Low-stock alert (items at or below LOW_STOCK_LIMIT)
   ====================================================================== */
#include "shop.h"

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
