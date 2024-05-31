#ifndef ADMININTERFACE_H
#define ADMININTERFACE_H

#include "Inventory.h"
#include <string>

class AdminInterface {
public:
    AdminInterface(Inventory& inventory);
    void start();

private:
    Inventory& inventory;
    int pin;

    void editInventory();
    void displayInventoryReport();
    void displaySalesReport();
    void changePin();
    void shutdown();
    
    // Helper
    void displayProductQuantities(const std::vector<Product> &products);
};

#endif // ADMININTERFACE_H
