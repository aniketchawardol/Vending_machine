#include <iostream>
#include <iomanip>
#include <algorithm>
#include <thread>
#include <chrono>


using namespace std;

VendingMachine::VendingMachine(Inventory& inventory) : inventory(inventory) {}

void VendingMachine::start() {
    int choice;
    do {
        cout << "-------------------------------------------------------------------------------" << endl;
        cout << setw(10) << "Menu:";
        cout << setw(20) << "1. Add Item";
        cout << setw(20) << "2. Cart";
        cout << setw(20) << "3. Back (Main Menu)" << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        string choice_str;
        cout << "\nEnter your choice: ";
        choice = Utils::inputChecker(choice_str);

        switch (choice) {
        case 1:
            addItemToCart();
            break;
        case 2:
            displayCart();
            if(!cart.empty()) {
                cout << "Options:" << endl;
                cout << "1. Edit Cart" << endl;
                cout << "2. Empty Cart" << endl;
                cout << "3. Check Out" << endl;
                cout << "4. Back" << endl;
                cout << "Enter your choice: ";
                int cartOption = Utils::inputChecker(choice_str);
                switch (cartOption) {
                case 1: editCart(); break;
                case 2: emptyCart(); break;
                case 3: checkout(); break;
                case 4: break;
                default: cout << "Invalid choice." << endl;
                }
            }
            break;
        case 3:
            return;
        default:
            cout << "Invalid choice." << endl;
        }

    } while (choice != 3);
}

void VendingMachine::displayTwoCategories(const string &cat1, const vector<Product> &p1,
                                          const string &cat2, const vector<Product> &p2) {
    cout << "---------------------------------------------\t---------------------------------------------\n";
    cout << "Category: " << setw(31) << left << cat1 << "\tCategory: " << setw(31) << left << cat2 << endl;
    cout << "---------------------------------------------\t---------------------------------------------\n";
    cout << "Code  |  Product Name        |  Price\t\tCode  |  Product Name        |  Price\n";
    cout << "---------------------------------------------\t---------------------------------------------\n";

    size_t maxSize = max(p1.size(), p2.size());

    for (size_t i = 0; i < maxSize; ++i) {
        if (i < p1.size()) {

            cout << setw(5) << p1[i].getCode() << " | " << setw(20) << left << p1[i].getName() << " | $" << p1[i].getPrice() << "\t\t";
        } else {
            cout << setw(36) << " " << "\t\t";
        }

        if (i < p2.size()) {

            cout << setw(5) << p2[i].getCode() << " | " << setw(20) << left << p2[i].getName() << " | $" << p2[i].getPrice() << endl;
        } else {
            cout << endl;
        }
    }
    cout << "---------------------------------------------\t---------------------------------------------\n";
}

void VendingMachine::displayCategories() {
    cout << endl
         << endl;
    cout << setw(60) << "Welcome to Vending Machine!" << endl;
    displayTwoCategories("Beverages", inventory.getBeverages(), "Snacks", inventory.getSnacks());
    displayTwoCategories("Candies", inventory.getCandies(), "Biscuits", inventory.getBiscuits());
}

void VendingMachine::addItemToCart() {
    displayCategories();
    string code_str, quantity_str;
    int code, quantity;
    Product *productPtr = nullptr;

    while (true) {
        cout << "\nEnter the product code to add to cart (0 to go back): ";
        code = Utils::inputChecker(code_str);
        if (code == 0) return;

        productPtr = inventory.findProduct(code);
        if (productPtr) break;
        
        cout << "Product not found." << endl;
    }

    cout << "Enter the quantity: ";
    quantity = Utils::inputChecker(quantity_str);
    if (quantity <= 0) {
        cout << "Invalid quantity." << endl;
        return;
    }



    int inCart = 0;

    int idx = findInCart(code);
    if (idx != -1) inCart = cart[idx].quantity;

    if (productPtr->getStock() >= (quantity + inCart)) {
        if (idx != -1) {
            cart[idx].quantity += quantity;
        } else {
            cart.push_back({*productPtr, quantity});
        }
        cout << "Added to cart." << endl;
    } else {
        cout << "Not enough stock. Available: " << productPtr->getStock() - inCart << endl;
    }
}

int VendingMachine::findInCart(int code) {
    for (size_t i = 0; i < cart.size(); ++i) {
        if (cart[i].product.getCode() == code) return i;
    }
    return -1;
}

void VendingMachine::displayCart() {
    cout << "\n-------------------------------------------------------------------------------" << endl;
    int headerSpacing = (80 - 4 - 5) / 2;
    cout << setw(headerSpacing) << "" << "Cart" << endl;
    cout << "-------------------------------------------------------------------------------" << endl;
    cout << "Sr. No. |  Code  |  Product Name        |  Quantity  |  Price  |  Total Price" << endl;
    cout << "-------------------------------------------------------------------------------" << endl;

    int srNo = 1;
    float totalPrice = 0;
    for (const auto &item : cart) {
        float totalItemPrice = item.product.getPrice() * item.quantity;
        totalPrice += totalItemPrice;
        cout << setw(7) << srNo++ << " | ";
        cout << setw(6) << item.product.getCode() << " | ";
        cout << setw(20) << left << item.product.getName() << " | ";
        cout << setw(10) << item.quantity << " | ";
        cout << setw(8) << item.product.getPrice() << " | ";
        cout << setw(12) << totalItemPrice << endl;
    }
    cout << "-------------------------------------------------------------------------------" << endl;
    cout << "Total Price: $" << totalPrice << endl;
}

void VendingMachine::editCart() {
    string srNo_str, newQuantity_str;
    cout << "\nEnter Sr. No. to edit: ";
    int srNo = Utils::inputChecker(srNo_str);

    if (srNo < 1 || srNo > static_cast<int>(cart.size())) {
        cout << "Invalid Sr No." << endl;
        return;
    }

    cout << "Enter new quantity: ";
    int newQuantity = Utils::inputChecker(newQuantity_str);
    if (newQuantity < 0) return;

    if (newQuantity == 0) {
        cart.erase(cart.begin() + (srNo - 1));
        cout << "Item removed." << endl;
    } else {
        CartItem& item = cart[srNo - 1];

        Product* p = inventory.findProduct(item.product.getCode());
        if (p && p->getStock() >= newQuantity) {
             item.quantity = newQuantity;
             cout << "Quantity updated." << endl;
        } else {
             cout << "Not enough stock." << endl;
        }
    }
    displayCart();
}

void VendingMachine::emptyCart() {
    cart.clear();
    cout << "Cart emptied." << endl;
}

void VendingMachine::checkout() {
    float totalPrice = 0;
    for (const auto &item : cart) {
        totalPrice += item.product.getPrice() * item.quantity;
    }
    displayCart();

    string amountPaid_str;
    cout << "Enter amount paid: ";
    float amountPaid = Utils::inputCheckerFloat(amountPaid_str);

    while (amountPaid < totalPrice) {
        cout << "Insufficient amount. Pay $" << totalPrice << ": ";
        amountPaid = Utils::inputCheckerFloat(amountPaid_str);
    }

    float change = amountPaid - totalPrice;
    cout << "Change: $" << change << endl;



    for (auto &item : cart) {

        inventory.restockProduct(item.product.getCode(), 
             inventory.findProduct(item.product.getCode())->getStock() - item.quantity);
        inventory.findProduct(item.product.getCode())->recordSale(item.quantity);
    }

    cart.clear();
    cout << "Thank you!" << endl;
    this_thread::sleep_for(chrono::seconds(2));
}
