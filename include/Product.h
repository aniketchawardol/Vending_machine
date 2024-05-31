#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>

class Product {
public:
    Product(int code, std::string name, float price, int stock = 30);
    
    int getCode() const;
    std::string getName() const;
    float getPrice() const;
    int getStock() const;
    int getQtySold() const;

    void setStock(int quantity);
    void reduceStock(int quantity);
    void recordSale(int quantity);
    void updateDetails(std::string newName, float newPrice, int newStock);

    void resetSales();


private:
    int code;
    std::string name;
    float price;
    int stock;
    int qtySold;
};

#endif // PRODUCT_H
