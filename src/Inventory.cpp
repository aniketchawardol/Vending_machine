#include "Inventory.h"

using namespace std;

Inventory::Inventory() {
    initializeDefaultProducts();
}


void Inventory::initializeDefaultProducts() {
    beverages = {
        Product(1, "Coca-Cola", 1.50),
        Product(2, "Pepsi", 1.50),
        Product(3, "Sprite", 1.30),
        Product(4, "Fanta", 1.45)};

    snacks = {
        Product(5, "Doritos", 2.00),
        Product(6, "Ruffles", 2.00),
        Product(7, "Lays", 1.80),
        Product(8, "Cheetos", 1.75)};

    candies = {
        Product(9, "KitKat", 1.00),
        Product(10, "Snickers", 1.25),
        Product(11, "Twix", 1.10),
        Product(12, "M&M's", 1.20)};

    biscuits = {
        Product(13, "Good Day", 0.75),
        Product(14, "Hide & Seek", 0.60),
        Product(15, "Parle G", 0.80),
        Product(16, "Bourbon", 1.00)};
}

vector<Product>& Inventory::getBeverages() { return beverages; }
vector<Product>& Inventory::getSnacks() { return snacks; }
vector<Product>& Inventory::getCandies() { return candies; }
vector<Product>& Inventory::getBiscuits() { return biscuits; }
const vector<Product>& Inventory::getDeletedProducts() const { return deletedProducts; }



Product* Inventory::findProduct(int code) {
    for (auto& p : beverages) if (p.getCode() == code) return &p;
    for (auto& p : snacks) if (p.getCode() == code) return &p;
    for (auto& p : candies) if (p.getCode() == code) return &p;
    for (auto& p : biscuits) if (p.getCode() == code) return &p;
    return nullptr;
}

bool Inventory::restockProduct(int code, int quantity) {
    Product* p = findProduct(code);
    if (p) {
        p->setStock(quantity);
        return true;
    }
    return false;
}

bool Inventory::replaceProduct(int code, string newName, int newStock, float newPrice) {
    Product* p = findProduct(code);
    if (p) {
        deletedProducts.push_back(*p);


        p->updateDetails(newName, newPrice, newStock);
        return true;
    }
    return false;
}

void Inventory::addToDeleted(const Product& p) {
    deletedProducts.push_back(p);
}
