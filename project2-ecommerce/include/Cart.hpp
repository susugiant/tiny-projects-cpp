#ifndef CART_HPP
#define CART_HPP

#include "Product.hpp"
#include <vector>

struct CartItem {
    int productId;
    int quantity;

    CartItem(int productId = 0, int quantity = 0)
        : productId(productId), quantity(quantity) {}
};

class Cart {
private:
    std::vector<CartItem> items;

public:
    void addItem(int productId, int quantity);
    bool removeItem(int productId);
    bool updateQuantity(int productId, int quantity);
    void clear();

    bool isEmpty() const;
    int getQuantity(int productId) const;
    const std::vector<CartItem>& getItems() const;

    double calculateTotal(const std::vector<Product>& products) const;
    void display(const std::vector<Product>& products) const;
};

#endif
