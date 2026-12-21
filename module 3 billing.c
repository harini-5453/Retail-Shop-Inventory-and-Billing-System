/* ======================================================================
   MODULE 3 : SHOPPING CART AND BILLING     
   Functions: newSale(), addToCart(), calculateBill()
   Concepts : arrays (cart), structures (Customer, Bill), pointers,
              auto storage class, extern taxRate
   UNIQUE FEATURE: Smart discount
        subtotal >= 1000 -> 5%,  subtotal >= 2000 -> 10%,
        plus extra 2% for loyalty members.
   ====================================================================== */
#include "shop.h"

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
