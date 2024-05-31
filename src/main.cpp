#include "Inventory.h"
#include "VendingMachine.h"
#include "AdminInterface.h"
#include "Utils.h"
#include <iostream>

using namespace std;

int main() {
    Inventory inventory;
    VendingMachine vm(inventory);
    AdminInterface admin(inventory);

    string choice_str;
    int choice;

    do {
        cout << "------------------------------------------" << endl;
        cout << "Main Menu" << endl;
        cout << "1. User Mode" << endl;
        cout << "2. Admin Mode" << endl;
        cout << "0. Exit" << endl;
        cout << "------------------------------------------" << endl;
        cout << "Enter choice: ";
        choice = Utils::inputChecker(choice_str);

        switch (choice) {
        case 1:
            vm.start();
            break;
        case 2:
            admin.start();
            break;
        case 0:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}
