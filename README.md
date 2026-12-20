# Retail Shop Inventory and Billing System (C Mini Project)

**Course:** C Programming (U25RCSG01)  |  **Project 8**  |  **Team size:** 4 members

## Problem Statement
Small retail shops often keep stock and bills in notebooks, which causes wrong
stock counts, calculation mistakes and no proper sales record. This program is a
console application that maintains product details, updates stock, processes
customer purchases, calculates bills with discounts and tax, generates invoices
and produces sales reports.

## Features
- Add, view, search and delete products
- Product identification by **barcode number or QR text** (union)
- Update stock (add new purchase / remove damaged items)
- Shopping cart with stock checking
- Bill calculation with discount and tax
- Invoice printed on screen and saved to file
- Sales report and invoice history
- All data saved in files, so nothing is lost when the program closes

## Unique Features
1. **Smart discount** - 5% off for bills of Rs 1000 or more, 10% off for Rs 2000 or more, plus an extra 2% for loyalty members.
2. **Low-stock alert** - after every sale the program warns about items with 5 or fewer pieces left, and a menu option lists all items to restock.
3. **Search by barcode / QR code** as well as ID and name (partial, case-insensitive).

## C Concepts Used
| Concept | Where |
|---|---|
| Arrays | `inventory[]`, cart `items[]` in `struct Bill` |
| Functions | `addProduct()`, `updateStock()`, `calculateBill()`, `generateInvoice()` and more |
| Pointers | `printProduct(const struct Product *)`, `calculateBill(struct Bill *)`, `addToCart(struct Bill *)` |
| Structures | `Product`, `Customer`, `Bill`, `CartItem` |
| Union | `union ProductCode` (barcode or QR) |
| File pointers | `inventory.dat` (binary), `sales.txt`, `invoices.txt` |
| `static` | invoice counter in `nextInvoiceNumber()` |
| `register` | loop counter in `searchProduct()` |
| `auto` | local variables in `calculateBill()` |
| `extern` | `inventory`, `productCount`, `taxRate` shared across files |

## Module Split (4 members)
| Member | Files | Functions |
|---|---|---|
| Member 1-HARINI V K | `module1_inventory.c`, `shop.h` | `addProduct()`, `displayProducts()`, `deleteProduct()`, `findIndexById()`, `printProduct()` |
| Member 2-SOWMYA A | `module2_stock.c` | `updateStock()`, `searchProduct()`, `lowStockAlert()` |
| Member 3-ROKITHA S | `module3_billing.c`, `module4_invoice.c` | `newSale()`, `addToCart()`, `calculateBill()`, `generateInvoice()`, `showInvoiceHistory()`, `nextInvoiceNumber()` |
| Member 4-NISHANTH | `module5_files_reports.c`, `main.c` | `saveProducts()`, `loadProducts()`, `salesReport()`, `setTaxRate()`, input helpers, main menu |

`shop.h` is the shared header (structures, union, extern variables, prototypes).

## How to Compile and Run

### Option A - Dev-C++ (single file, easiest)
1. Open `retail_shop_all.c` in Dev-C++ (the file must end in `.c`).
2. Press **F11** (Compile & Run).

### Option B - Dev-C++ project (all modules joined)
1. File -> New -> Project -> **Console Application**, choose **C Project**, name it `RetailShop`.
2. Delete the default `main.c` from the project.
3. Project -> **Add to Project** and select `main.c`, `module1_inventory.c`, `module2_stock.c`, `module3_billing.c`, `module4_invoice.c`, `module5_files_reports.c`. Keep `shop.h` in the same folder.
4. Press **F11**.

### Option C - GCC command line
```
gcc main.c module1_inventory.c module2_stock.c module3_billing.c module4_invoice.c module5_files_reports.c -o shop
./shop
```

## Sample Flow
1. Choose `1` and add a few products.
2. Choose `6` for a new sale, enter customer details, add items by ID, enter `0` to finish, confirm.
3. Choose `7` to see the sales report.

## Files Created by the Program
- `inventory.dat` - product data and tax rate
- `sales.txt` - one line per sale (used for reports)
- `invoices.txt` - full printed invoices


## Team
| Member | Name | GitHub username |
|---|---|---|
| 1 | Harini V K | harini-5453 |
| 2 | Sowmya A | sowmya6174 |
| 3 | Rokitha S | rokitha1104 |
| 4 | Nishanth | |
