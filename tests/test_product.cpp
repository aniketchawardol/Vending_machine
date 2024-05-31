#include <gtest/gtest.h>
#include "Product.h"

TEST(ProductTest, ConstructorAndGetters) {
    Product p(1, "Coke", 1.50, 10);
    EXPECT_EQ(p.getCode(), 1);
    EXPECT_EQ(p.getName(), "Coke");
    EXPECT_FLOAT_EQ(p.getPrice(), 1.50);
    EXPECT_EQ(p.getStock(), 10);
}

TEST(ProductTest, StockManagement) {
    Product p(1, "Coke", 1.50, 10);
    p.reduceStock(5);
    EXPECT_EQ(p.getStock(), 5);
    
    p.reduceStock(10); // Should fail/do nothing based on logic check
    EXPECT_EQ(p.getStock(), 5);
    
    p.setStock(20);
    EXPECT_EQ(p.getStock(), 20);
}
