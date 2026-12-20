# Algorithm and Flowchart

## Main Algorithm
1. Start. Load products and tax rate from `inventory.dat` (if it exists).
2. Show menu and read choice.
3. Run the chosen module:
   - 1 Add product, 2 View products, 3 Update stock, 4 Search product
   - 5 Low stock alert, 6 New sale, 7 Sales report, 8 Invoice history
   - 9 Set tax rate, 10 Delete product
4. Repeat from step 2 until choice is 0.
5. Save data to file. Stop.

## New Sale Algorithm (Billing + Invoice)
1. Read customer name, phone and loyalty status.
2. Show product list.
3. Repeat: read product ID; if 0, stop. Check product exists and stock is enough; add to cart.
4. If cart is empty, cancel.
5. `calculateBill()`:
   - subtotal = sum of (price x qty)
   - rate = 10% if subtotal >= 2000, 5% if >= 1000, else 0%
   - if loyalty member, rate = rate + 2%
   - discount = subtotal x rate / 100
   - tax = (subtotal - discount) x taxRate / 100
   - total = subtotal - discount + tax
6. Ask for confirmation. If no, cancel.
7. Reduce stock. `generateInvoice()`: get next invoice number, print invoice, save to `invoices.txt`, save a line to `sales.txt`.
8. Save inventory. Warn about low-stock items.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Load inventory.dat]
    B --> C[/Show menu, read choice/]
    C --> D{Choice}
    D -->|1| E[addProduct]
    D -->|2| F[displayProducts]
    D -->|3| G[updateStock]
    D -->|4| H[searchProduct]
    D -->|5| I[lowStockAlert]
    D -->|6| J[newSale]
    D -->|7| K[salesReport]
    D -->|8| L[showInvoiceHistory]
    D -->|9| M[setTaxRate]
    D -->|10| N[deleteProduct]
    D -->|0| O[Save data]
    E --> C
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> P([End])
```

### New Sale Flowchart

```mermaid
flowchart TD
    A([newSale]) --> B[/Read customer details/]
    B --> C[Show products]
    C --> D[/Read product ID/]
    D --> E{ID = 0?}
    E -->|No| F{Product exists and stock enough?}
    F -->|Yes| G[Add to cart]
    F -->|No| H[Show error]
    G --> D
    H --> D
    E -->|Yes| I{Cart empty?}
    I -->|Yes| J([Cancel])
    I -->|No| K[calculateBill]
    K --> L{Confirm?}
    L -->|No| J
    L -->|Yes| M[Reduce stock]
    M --> N[generateInvoice]
    N --> O[Save files and show low-stock alerts]
    O --> P([End])
```
