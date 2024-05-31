#include <gtest/gtest.h>
#include "Inventory.h"

TEST(InventoryTest, DefaultInitialization) {
    Inventory inv;
    EXPECT_FALSE(inv.getBeverages().empty());
    EXPECT_EQ(inv.getBeverages()[0].getName(), "Coca-Cola");
}

TEST(InventoryTest, FindProduct) {
    Inventory inv;
    Product* p = inv.findProduct(1);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->getCode(), 1);
    
    Product* missing = inv.findProduct(999);
    EXPECT_EQ(missing, nullptr);
}

TEST(InventoryTest, RestockProduct) {
    Inventory inv;
    EXPECT_TRUE(inv.restockProduct(1, 50));
    EXPECT_EQ(inv.findProduct(1)->getStock(), 50);
}

TEST(InventoryTest, ReplaceProduct) {
    Inventory inv;
    EXPECT_TRUE(inv.replaceProduct(1, "NewCoke", 100, 2.0));
    
    Product* p = inv.findProduct(1);
    EXPECT_EQ(p->getName(), "NewCoke");
    EXPECT_EQ(p->getStock(), 100);
    EXPECT_FLOAT_EQ(p->getPrice(), 2.0);
    
    EXPECT_EQ(inv.getDeletedProducts().size(), 1);
}
