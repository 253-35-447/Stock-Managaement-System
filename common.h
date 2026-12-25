#ifndef COMMON_H
#define COMMON_H
#include <stdio.h>
#define MAX_PRODUCTS 200
#define MAX_USERS 200
#define MAX_SALES 1000
#define MAX_EMI 500
#define MAX_PAYMENTS 5000
#define NAME_LEN 64
#define PASS_LEN 33
#define CAT_LEN 32

typedef struct { int id; char name[NAME_LEN], category[CAT_LEN]; int qty; double cost, price, offer; } Product;
typedef struct { char username[NAME_LEN], hash[PASS_LEN], fullname[NAME_LEN], shop[CAT_LEN]; } Account;
typedef struct { int id, productId, qty; char product[NAME_LEN], customer[NAME_LEN], shop[CAT_LEN], date[16]; double total, paid; char customerUsername[NAME_LEN], ownerUsername[NAME_LEN]; } Sale;
typedef struct { int id, productId, months; char customer[NAME_LEN], product[NAME_LEN], date[16]; double monthly, total; } EMI;
extern Product products[MAX_PRODUCTS]; extern int productCount;
extern Account owners[MAX_USERS], customers[MAX_USERS]; extern int ownerCount, customerCount;
extern Sale sales[MAX_SALES]; extern int saleCount; extern EMI emis[MAX_EMI]; extern int emiCount;
void clearScreen(void); void openBrowserDashboard(void); void initSystem(void); void saveProducts(void); void saveAccounts(void); void saveSales(void); void saveEMI(void);
void seedProducts(void); void showProducts(const char *shop); void chooseShop(char *shop);
int readInt(const char *prompt); double readDouble(const char *prompt); void readText(const char *prompt,char *out,int size); void pauseScreen(void);
void md5String(const char *input,char output[33]); int loginAccount(Account *a,int count,const char *role); int usernameTaken(const char *name);
void registerOwner(void); void registerCustomer(void); void changePassword(Account *a);
void ownerMenu(Account *a); void showOwnerDashboard(const Account *a); void showAdminAnalytics(void); void showOwnerAnalytics(const Account *a); void showCustomerAnalytics(const Account *a); void customerMenu(Account *a); void adminMenu(void);
void addProduct(const char *shop); void stockUpdate(const char *shop); void sellProduct(const char *shop,const char *customer,const char *customerUsername,const char *ownerUsername); void showSales(const char *shop,const char *ownerUsername); void buyEMI(const char *customer); void showEMI(const char *customer);
void showMonthlyReport(const char *shop,const char *customer,const char *ownerUsername);
void showDueRecords(const char *customerUsername,const char *ownerUsername,const char *shop);
void collectDuePayment(const char *customerUsername,const char *ownerUsername,const char *shop);
void showPaymentHistory(const char *customerUsername,const char *ownerUsername,const char *shop);
#endif
