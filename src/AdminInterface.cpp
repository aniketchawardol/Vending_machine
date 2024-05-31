#include "AdminInterface.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

AdminInterface::AdminInterface(Inventory& inventory) : inventory(inventory), pin(1234) {}

void AdminInterface::start() {
    string pin_str;
    while (true) {
        cout << "Enter pin (0 to cancel): ";
        int inputPin = Utils::inputChecker(pin_str);
        if (inputPin == 0) return;
        if (inputPin == pin) break;
        cout << "Invalid pin" << endl;
    }

    int choice;
    do {
        cout << "\nWelcome to Admin Panel" << endl;
        cout << "1. Edit Inventory" << endl;
        cout << "2. Check Inventory" << endl;
        cout << "3. Sales Report" << endl;
        cout << "4. Change Password" << endl;
        cout << "5. Shut Down" << endl;
        cout << "6. Exit" << endl;

        string choice_str;
        cout << "Enter choice: ";
        choice = Utils::inputChecker(choice_str);

        switch (choice) {
        case 1: editInventory(); break;
        case 2: displayInventoryReport(); break;
        case 3: displaySalesReport(); break;
        case 4: changePin(); break;
        case 5: shutdown(); break;
        case 6: return;
        default: cout << "Invalid choice." << endl;
        }
    } while (choice != 6);
}

void AdminInterface::displayInventoryReport() {
    cout << endl << setw(20) << "Inventory Report" << endl;
    cout << "---------------------------------------------\n";
    cout << "Code       Name       Stock Quantity\n";
    cout << "---------------------------------------------\n";
    displayProductQuantities(inventory.getBeverages());
    displayProductQuantities(inventory.getSnacks());
    displayProductQuantities(inventory.getCandies());
    displayProductQuantities(inventory.getBiscuits());
}

void AdminInterface::displayProductQuantities(const vector<Product> &products) {
    for (const auto &product : products) {
        cout << setw(5) << product.getCode() << " | "
             << setw(20) << left << product.getName() << " | "
             << setw(10) << product.getStock() << endl;
    }
}


void AdminInterface::editInventory() {
    displayInventoryReport();
    string choice_str;
    cout << "1.Restock Product\n2.Replace Product\n0.Cancel\nChoice: ";
    int choice = Utils::inputChecker(choice_str);

    if (choice == 1) {

        cout << "Enter Item Number to restock: ";
        int itemNum = Utils::inputChecker(choice_str);
        
        cout << "Enter new quantity: ";

        int qty = Utils::inputChecker(choice_str);
        if(inventory.restockProduct(itemNum, qty)) {
             cout << "Updated." << endl;
        } else {
             cout << "Invalid product." << endl;
        }
    } else if (choice == 2) {

        cout << "Enter Item Number to replace: ";
        int code = Utils::inputChecker(choice_str);
        cout << "New Name: ";
        string name; cin >> name;
        cout << "Stock: ";

        int stock = Utils::inputChecker(choice_str);
        cout << "Price: ";
        string p_str;
        float price = Utils::inputCheckerFloat(p_str);
        
        if(inventory.replaceProduct(code, name, stock, price)) {
            cout << "Replaced." << endl;
        } else {
            cout << "Invalid code." << endl;
        }
    }
}

void AdminInterface::displaySalesReport() {


    cout << setw(10) << "Code" << setw(20) << "Name" << setw(10) << "Sold" << setw(10) << "Price" << endl;
    auto printer = [](const vector<Product>& p){
        for(const auto& x : p) {
            cout << setw(10) << x.getCode() << setw(20) << x.getName() << setw(10) << x.getQtySold() << setw(10) << x.getPrice() << endl;
        }
    };
    printer(inventory.getBeverages());
    printer(inventory.getSnacks());
    printer(inventory.getCandies());
    printer(inventory.getBiscuits());
    printer(inventory.getDeletedProducts());
}

void AdminInterface::changePin() {
    cout << "Enter current pin: ";
    string p;
    if (Utils::inputChecker(p) == pin) {
        cout << "Enter new pin: ";
        pin = Utils::inputChecker(p);
        cout << "Changed." << endl;
    } else {
        cout << "Wrong pin." << endl;
    }
}

void AdminInterface::shutdown() {
    cout << "Shutting down..." << endl;
    exit(0);
}
