SHOPSTOCK - FINAL PROJECT (FULL / ADMIN / OWNER / CUSTOMER)
==========================================================

PROJECT FILES
-------------
ShopStock_Full_Project.cbp  Combined application (recommended for easiest use)
ShopStock_Admin.cbp        Admin-only Code::Blocks project
ShopStock_Owner.cbp        Owner-only Code::Blocks project
ShopStock_Customer.cbp     Customer-only Code::Blocks project

All three actor projects use the SAME common.c/common.h and the SAME data files
in this folder. Keep all three .cbp files, source files and data files together.
The three separate projects are not separate databases. They share the same
products, accounts, sales, dues, EMI and payment-history files.

HOW TO RUN
----------
1. Extract the complete project folder.
2. Open the desired .cbp file in Code::Blocks.
3. Build and Run (F9).
4. For the combined project, select Admin / Shop Owner / Customer from its menu.
5. For separate projects, open the matching Admin, Owner or Customer .cbp.

IMPORTANT DATA-SHARING RULES
----------------------------
- Keep all three .cbp files and all .c/.h files in the SAME folder.
- Run the program from that folder so every actor reads/writes the same .txt files.
- Do not run two actor executables at the same time. This is a local text-file
  educational database, not a concurrent multi-user server database.
- Before replacing/updating source code, back up the whole folder, especially
  products.txt, owners.txt, customers.txt, sales.txt, payments.txt and emi.txt.
- Existing sale records are migrated to customer/owner usernames when possible.
  Existing sale totals and payments are retained.

BAKI DEO / PAYMENT FLOW
-----------------------
Customer checkout offers two choices:
1. FULL PAYMENT: the customer pays the complete sale amount.
2. BAKI DEO: the customer pays a partial amount now; the remaining amount is
   saved as due against that customer's username, the shop owner's username,
   product, category, sale ID and date.

Customer can view their own due and payment history and make later payments.
Owner can create a sale for a registered customer, view only their own due
records, and record later payments received. Admin can view all dues and payment
history and record an administrative payment. Each payment is appended to
payments.txt, while the running paid/due balance is stored in sales.txt.

DATA FILES
----------
products.txt   Product, category, stock, cost, price and discount
owners.txt     Owner login and shop-category accounts
customers.txt  Customer login accounts
sales.txt      Sales, customer/owner usernames, total, paid and remaining due
payments.txt   Individual payment events (sale ID, customer, owner, amount, date)
emi.txt        Existing educational EMI records

SAMPLE LOGIN (fresh folder)
---------------------------
Admin:     admin / admin123
Owners:    owner1..owner5 / owner123
Customers: customer1..customer10 / cust123
Sample accounts and November 2026 sample sales are fictional demo data.

BROWSER DASHBOARD
-----------------
dashboard.html remains a standalone presentation/demo page. It is not live
connected to the C program's text files. The interconnected live records are
shared by the three Code::Blocks actor applications.

NEXT DEVELOPMENT STEP: LLAMA AI
-------------------------------
When adding Llama later, preserve the existing data files and formats. Do not
reset products.txt, owners.txt, customers.txt, sales.txt, payments.txt or emi.txt.
Llama should read the shared records for answering questions only unless the
user explicitly confirms an action. Any AI-created sale/payment must call the
existing validated sale/payment functions; it must never edit balances directly.

This is a local educational C application using text-file persistence. It is
not a production online payment gateway or concurrent cloud database.
