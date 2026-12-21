/* ======================================================================
   MODULE 4 : INVOICE GENERATION            
   Functions: generateInvoice(), showInvoiceHistory(), nextInvoiceNumber()
   Concepts : file pointers, static storage class (invoice count),
              pointers, structures
   ====================================================================== */
#include "shop.h"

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
