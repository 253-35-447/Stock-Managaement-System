#include "common.h"
#include "admin.h"
#include "owner.h"
#include "customer.h"

int main(void)
{
    int choice;

    for (;;) {
        clearScreen();
        puts("========================================");
        puts("       SHOPSTOCK MANAGEMENT SYSTEM");
        puts("========================================");
        puts("1. Admin Module");
        puts("2. Shop Owner Module");
        puts("3. Customer Module");
        puts("0. Exit");
        puts("----------------------------------------");

        choice = readInt("Select module: ");

        switch (choice) {
            case 1:
                runAdmin();
                break;
            case 2:
                runOwner();
                break;
            case 3:
                runCustomer();
                break;
            case 0:
                puts("Thank you for using ShopStock.");
                return 0;
            default:
                puts("Invalid choice. Please try again.");
                pauseScreen();
                break;
        }
    }
}
