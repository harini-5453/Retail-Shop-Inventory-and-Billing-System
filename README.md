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
## Screenshots
<img width="450" height="362" alt="Screenshot 2026-12-20 160201" src="https://github.com/user-attachments/assets/5163be92-a94a-4298-a3d9-1d877ccdf1f5" />
<img width="516" height="398" alt="Screenshot 2026-12-20 160144" src="https://github.com/user-attachments/assets/7280a522-8e60-42a6-b4d4-92d48688819a" />
<img width="345" height="57" alt="Screenshot 2026-12-20 160024" src="https://github.com/user-attachments/assets/e177adbd-a43e-408b-a183-4d3507216a9b" />
<img width="270" height="76" alt="Screenshot 2026-12-20 155610" src="https://github.com/user-attachments/assets/38b5c0c1-eecd-4161-8bfd-4b19847b988e" />
<img width="310" height="100" alt="Screenshot 2026-12-20 155605" src="https://github.com/user-attachments/assets/677e243b-025f-4d04-8407-6a7564532275" />
<img width="459" height="343" alt="Screenshot 2026-12-20 155532" src="https://github.com/user-attachments/assets/a576728c-e47b-4a8c-8054-533abfe40cd7" />
<img width="346" height="152" alt="Screenshot 2026-12-20 155508" src="https://github.com/user-attachments/assets/8752dedb-aeb3-4215-9dd4-421dee9ae63e" />
<img width="469" height="182" alt="Screenshot 2026-12-20 155432" src="https://github.com/user-attachments/assets/ad47e93b-4391-4b43-afc0-195e1ff7cf0d" />
<img width="560" height="321" alt="Screenshot 2026-12-20 132919" src="https://github.com/user-attachments/assets/fd6dc247-be12-4108-928c-078c438f99bb" />
<img width="513" height="160" alt="Screenshot 2026-12-20 155550" src="https://github.com/user-attachments/assets/69ea5945-2f27-4dbf-86f0-31658c23fbcc" />
<img width="507" height="181" alt="Screenshot 2026-12-20 160130" src="https://github.com/user-attachments/assets/b64e104e-bef6-44eb-b392-b0379ba76a3c" />

## Team
| Member | Name | GitHub username |
|---|---|---|
| 1 | Harini V K | harini-5453 |
| 2 | Sowmya A | sowmya6174 |
| 3 | Rokitha S | rokitha1104 |
| 4 | Nishanth A|nishanth5494 |
