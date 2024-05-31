#include "Product.h"

using namespace std;

Product::Product(int code, string name, float price, int stock)
    : code(code), name(name), price(price), stock(stock), qtySold(0) {}

int Product::getCode() const { return code; }
string Product::getName() const { return name; }
float Product::getPrice() const { return price; }

int Product::getStock() const { return stock; }
int Product::getQtySold() const { return qtySold; }

void Product::setStock(int quantity) {
    if(quantity >= 0) stock = quantity;
}

void Product::reduceStock(int quantity) {
    if (quantity > 0 && stock >= quantity) {
        stock -= quantity;
    }
}

void Product::recordSale(int quantity) {
    if (quantity > 0) {
        qtySold += quantity;
    }
}

void Product::updateDetails(string newName, float newPrice, int newStock) {
    name = newName;
    price = newPrice;
    setStock(newStock);
    qtySold = 0;
}



void Product::resetSales() {
    qtySold = 0;
}
