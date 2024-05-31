#ifndef VENDINGMACHINE_H
#define VENDINGMACHINE_H

#include "Inventory.h"
#include <vector>
#include <utility> // for std::pair
#include <string>

// Represents a user session
class VendingMachine {
public:
    VendingMachine(Inventory& inventory);

    void start();

private:
    Inventory& inventory;
    struct CartItem {
        Product product;
        int quantity;
    };
    std::vector<CartItem> cart;

    // UI Helpers
    void displayCategories();
    void displayTwoCategories(const std::string &cat1, const std::vector<Product> &p1,
                              const std::string &cat2, const std::vector<Product> &p2);
    void displayCart();

    // Logic
    void addItemToCart();
    void editCart();
    void emptyCart();
    void checkout();
    
    // Helper to find index in cart
    int findInCart(int code);
};

#endif // VENDINGMACHINE_H
