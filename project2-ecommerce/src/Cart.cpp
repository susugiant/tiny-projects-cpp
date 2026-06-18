#include "Cart.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

static const Product* findProductConst(const vector<Product>& products, int productId) {
    for (const Product& product : products) {
        if (product.getId() == productId) {
            return &product;
        }
    }
    return nullptr;
}

void Cart::addItem(int productId, int quantity) {
    if (quantity <= 0) return;

    for (CartItem& item : items) {
        if (item.productId == productId) {
            item.quantity += quantity;
            return;
        }
    }

    items.push_back(CartItem(productId, quantity));
}

bool Cart::removeItem(int productId) {
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->productId == productId) {
            items.erase(it);
            return true;
        }
    }
    return false;
}

bool Cart::updateQuantity(int productId, int quantity) {
    if (quantity <= 0) {
        return removeItem(productId);
    }

    for (CartItem& item : items) {
        if (item.productId == productId) {
            item.quantity = quantity;
            return true;
        }
    }
    return false;
}

void Cart::clear() {
    items.clear();
}

bool Cart::isEmpty() const {
    return items.empty();
}

int Cart::getQuantity(int productId) const {
    for (const CartItem& item : items) {
        if (item.productId == productId) {
            return item.quantity;
        }
    }
    return 0;
}

const vector<CartItem>& Cart::getItems() const {
    return items;
}

double Cart::calculateTotal(const vector<Product>& products) const {
    double total = 0.0;

    for (const CartItem& item : items) {
        const Product* product = findProductConst(products, item.productId);
        if (product != nullptr) {
            total += product->getPrice() * item.quantity;
        }
    }

    return total;
}

void Cart::display(const vector<Product>& products) const {
    if (items.empty()) {
        cout << "Your cart is empty.\n";
        return;
    }

    cout << "\n================ YOUR CART ================\n";
    cout << left << setw(5) << "ID"
         << setw(24) << "Name"
         << setw(12) << "Price"
         << setw(10) << "Quantity"
         << setw(12) << "Subtotal" << endl;
    cout << "------------------------------------------------------------\n";

    for (const CartItem& item : items) {
        const Product* product = findProductConst(products, item.productId);
        if (product != nullptr) {
            double subtotal = product->getPrice() * item.quantity;
            cout << left << setw(5) << product->getId()
                 << setw(24) << product->getName()
                 << setw(12) << fixed << setprecision(0) << product->getPrice()
                 << setw(10) << item.quantity
                 << setw(12) << fixed << setprecision(0) << subtotal << endl;
        }
    }

    cout << "------------------------------------------------------------\n";
    cout << "Total: " << fixed << setprecision(0) << calculateTotal(products) << "\n";
}
