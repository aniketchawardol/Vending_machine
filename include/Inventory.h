#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"
#include <vector>
#include <string>

class Inventory {
public:
    Inventory();

    // Initialize default products
    void initializeDefaultProducts();

    std::vector<Product>& getBeverages();
    std::vector<Product>& getSnacks();
    std::vector<Product>& getCandies();
    std::vector<Product>& getBiscuits();
    const std::vector<Product>& getDeletedProducts() const;

    Product* findProduct(int code);
    
    // Admin operations
    bool restockProduct(int code, int quantity);
    bool replaceProduct(int code, std::string newName, int newStock, float newPrice);
    
    // Reporting
    void addToDeleted(const Product& p);

private:
    std::vector<Product> beverages;
    std::vector<Product> snacks;
    std::vector<Product> candies;
    std::vector<Product> biscuits;
    std::vector<Product> deletedProducts;
};

#endif // INVENTORY_H
