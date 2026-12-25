#include "common.h"
#include "owner.h"

int runOwner(void)
{
    int choice;
    int accountIndex;

    initSystem();
    clearScreen();

    puts("========================================");
    puts("           SHOP OWNER MODULE");
    puts("========================================");
    puts("1. Login");
    puts("2. Register");

    choice = readInt("Select an option: ");
    if (choice == 2) {
        registerOwner();
    } else if (choice != 1) {
        puts("Invalid choice.");
        pauseScreen();
        return 0;
    }

    accountIndex = loginAccount(owners, ownerCount, "owner");
    if (accountIndex < 0) {
        return 0;
    }

    ownerMenu(&owners[accountIndex]);
    return 0;
}

#ifndef SHOPSTOCK_ALL_IN_ONE
int main(void)
{
    return runOwner();
}
#endif

void ownerMenu(Account *account)
{
    int choice;

    do {
        clearScreen();
        showOwnerDashboard(account);

        puts("\n+--------------------------------------------------+");
        puts("|                 OWNER WORKSPACE                  |");
        puts("+--------------------------------------------------+");
        puts("| INVENTORY                                        |");
        puts("|  1. View My Category Products                    |");
        puts("|  2. Add New Product                              |");
        puts("|  3. Update Stock (IN / OUT)                      |");
        puts("|                                                  |");
        puts("| SALES & REPORTS                                  |");
        puts("|  4. Create Sale / Billing                        |");
        puts("|  5. Sales History & Revenue                      |");
        puts("|  6. Monthly Sales & Customer Activity            |");
        puts("|  7. View Customer Dues & Payment History         |");
        puts("|  8. Collect Customer Due Payment                |");
        puts("|                                                  |");
        puts("| ACCOUNT & ANALYTICS                              |");
        puts("|  9. Change Password                              |");
        puts("| 10. Open Browser Dashboard                       |");
        puts("+--------------------------------------------------+");

        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1:
                showProducts(account->shop);
                pauseScreen();
                break;
            case 2:
                addProduct(account->shop);
                pauseScreen();
                break;
            case 3:
                stockUpdate(account->shop);
                pauseScreen();
                break;
            case 4:
                sellProduct(account->shop, NULL, NULL, account->username);
                pauseScreen();
                break;
            case 5:
                showSales(account->shop, account->username);
                pauseScreen();
                break;
            case 6:
                showMonthlyReport(account->shop, NULL, account->username);
                pauseScreen();
                break;
            case 7:
                showDueRecords(NULL, account->username, account->shop);
                showPaymentHistory(NULL, account->username, account->shop);
                pauseScreen();
                break;
            case 8:
                collectDuePayment(NULL, account->username, account->shop);
                pauseScreen();
                break;
            case 9:
                changePassword(account);
                break;
            case 10:
                openBrowserDashboard();
                pauseScreen();
                break;
            case 0:
                puts("Owner logged out.");
                break;
            default:
                puts("Invalid option.");
                pauseScreen();
                break;
        }
    } while (choice != 0);
}
