/* ======================================================================
   MODULE 1 : PRODUCT MANAGEMENT            
   Functions: addProduct(), displayProducts(), deleteProduct(),
              findIndexById(), printProduct()
   Concepts : arrays, structures, union, pointers, functions
   ====================================================================== */
#include "shop.h"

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
