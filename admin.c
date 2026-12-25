#include "common.h"
#include "admin.h"
#include <string.h>
#include <stdlib.h>

static void adminPause(void){ pauseScreen(); clearScreen(); }
static void dashboard(void){
    int i, low=0, out=0; double revenue=0, collected=0;
    for(i=0;i<productCount;i++){ if(products[i].qty<=5) low++; if(products[i].qty==0) out++; }
    for(i=0;i<saleCount;i++){ revenue+=sales[i].total; collected+=sales[i].paid; }
    puts("\n========== ADMIN OVERVIEW ==========");
    printf("Total products       : %d\n",productCount);
    printf("Registered owners    : %d\n",ownerCount);
    printf("Registered customers : %d\n",customerCount);
    printf("Recorded sales       : %d\n",saleCount);
    printf("EMI records          : %d\n",emiCount);
    printf("Low-stock products   : %d (stock <= 5)\n",low);
    printf("Out-of-stock products: %d\n",out);
    printf("Total sales value    : %.2f BDT\n",revenue);
    printf("Collected amount     : %.2f BDT\n",collected);
    printf("Outstanding due      : %.2f BDT\n",revenue-collected);
    puts("====================================");
}
static void lowStock(void){
    int i,found=0;
    puts("\n========== LOW STOCK ALERT (5 OR LESS) ==========");
    printf("%-5s %-22s %-20s %8s\n","ID","Product","Category","Stock");
    for(i=0;i<productCount;i++) if(products[i].qty<=5){
        printf("%-5d %-22s %-20s %8d\n",products[i].id,products[i].name,products[i].category,products[i].qty); found=1;
    }
    if(!found) puts("No low-stock products. Inventory looks good.");
}
static void searchProduct(void){
    char key[NAME_LEN]; int i,found=0;
    readText("Enter product name keyword: ",key,sizeof key);
    printf("\n%-5s %-22s %-20s %8s %12s\n","ID","Product","Category","Stock","Price");
    for(i=0;i<productCount;i++) if(strstr(products[i].name,key)||strstr(products[i].category,key)){
        printf("%-5d %-22s %-20s %8d %12.2f\n",products[i].id,products[i].name,products[i].category,products[i].qty,products[i].price); found=1;
    }
    if(!found) puts("No matching product found.");
}
static void adminStockUpdate(void){
    int id,i,mode,q;
    showProducts(NULL); id=readInt("Product ID to update: ");
    for(i=0;i<productCount;i++) if(products[i].id==id) break;
    if(i==productCount){ puts("Product ID not found."); return; }
    printf("Selected: %s | Current stock: %d\n",products[i].name,products[i].qty);
    mode=readInt("1. Stock IN  2. Stock OUT: "); q=readInt("Quantity: ");
    if(q<=0 || (mode!=1&&mode!=2) || (mode==2&&q>products[i].qty)){ puts("Invalid stock operation."); return; }
    products[i].qty += (mode==1?q:-q); saveProducts(); puts("Inventory updated successfully.");
}
static void updatePriceOffer(void){
    int id,i; double price,offer;
    showProducts(NULL); id=readInt("Product ID: ");
    for(i=0;i<productCount;i++) if(products[i].id==id) break;
    if(i==productCount){ puts("Product not found."); return; }
    printf("Current selling price: %.2f | Current offer: %.1f%%\n",products[i].price,products[i].offer);
    price=readDouble("New selling price: "); offer=readDouble("New offer percentage (0-90): ");
    if(price<products[i].cost || offer>90){ puts("Invalid values. Price cannot be below cost; offer must be 0-90."); return; }
    products[i].price=price; products[i].offer=offer; saveProducts(); puts("Price and offer updated.");
}
static void listAccounts(void){
    int i;
    puts("\n========== REGISTERED SHOP OWNERS ==========");
    if(!ownerCount) puts("No owners registered.");
    for(i=0;i<ownerCount;i++) printf("%d. %s | Username: %s | Shop: %s\n",i+1,owners[i].fullname,owners[i].username,owners[i].shop);
    puts("\n========== REGISTERED CUSTOMERS ==========");
    if(!customerCount) puts("No customers registered.");
    for(i=0;i<customerCount;i++) printf("%d. %s | Username: %s\n",i+1,customers[i].fullname,customers[i].username);
}
void adminMenu(void){
    char u[64],p[100]; int c;
    clearScreen();
    puts("========================================"); puts("          SHOPSTOCK ADMIN LOGIN"); puts("========================================");
    readText("Admin username: ",u,sizeof u); readText("Admin password: ",p,sizeof p);
    if(strcmp(u,"admin")||strcmp(p,"admin123")){ puts("Admin login failed."); return; }
    clearScreen(); puts("Welcome, Administrator!");
    do {
        puts("\n============== ADMIN DASHBOARD ==============\n"
             "1. Dashboard overview / business summary\n"
             "2. View all products\n"
             "3. Search product\n"
             "4. Low-stock and out-of-stock alerts\n"
             "5. Update inventory (Stock IN/OUT)\n"
             "6. Update product price / discount\n"
             "7. View all sales and revenue report\n"
             "8. Register shop owner\n"
             "9. Register customer\n"
             "10. View owners and customers\n"
             "11. View all EMI records\n"
             "12. Monthly sales + customer activity report\n"
             "13. Open browser dashboard\n"
             "14. View all outstanding dues\n"
             "15. Collect due payment\n"
             "16. View all payment history\n"
             "0. Logout / Exit\n"
             "============================================");
        c=readInt("Select admin option: ");
        switch(c){
            case 1: clearScreen(); dashboard(); adminPause(); break;
            case 2: clearScreen(); showProducts(NULL); adminPause(); break;
            case 3: clearScreen(); searchProduct(); adminPause(); break;
            case 4: clearScreen(); lowStock(); adminPause(); break;
            case 5: clearScreen(); adminStockUpdate(); adminPause(); break;
            case 6: clearScreen(); updatePriceOffer(); adminPause(); break;
            case 7: clearScreen(); showSales(NULL,NULL); adminPause(); break;
            case 8: clearScreen(); registerOwner(); adminPause(); break;
            case 9: clearScreen(); registerCustomer(); adminPause(); break;
            case 10: clearScreen(); listAccounts(); adminPause(); break;
            case 11: clearScreen(); showEMI(NULL); adminPause(); break;
            case 12: clearScreen(); showMonthlyReport(NULL,NULL,NULL); adminPause(); break;
            case 13: openBrowserDashboard(); adminPause(); break;
            case 14: clearScreen(); showDueRecords(NULL,NULL,NULL); adminPause(); break;
            case 15: clearScreen(); collectDuePayment(NULL,NULL,NULL); adminPause(); break;
            case 16: clearScreen(); showPaymentHistory(NULL,NULL,NULL); adminPause(); break;
            case 0: clearScreen(); puts("Admin logged out."); break;
            default: puts("Invalid option."); adminPause(); break;
        }
    } while(c!=0);
}
int runAdmin(void){ initSystem(); adminMenu(); return 0; }
#ifndef SHOPSTOCK_ALL_IN_ONE
int main(void){ return runAdmin(); }
#endif
