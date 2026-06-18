#include "FileManager.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

static vector<string> splitString(const string& text, char delimiter) {
    vector<string> parts;
    string item;
    stringstream ss(text);
    while (getline(ss, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

vector<Product> FileManager::loadProducts(const string& filePath) {
    vector<Product> products;
    ifstream file(filePath);

    if (!file.is_open()) {
        return products;
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            Product product = Product::fromFileLine(line);
            if (product.getId() != 0) {
                products.push_back(product);
            }
        }
    }

    file.close();
    return products;
}

void FileManager::saveProducts(const string& filePath, const vector<Product>& products) {
    ofstream file(filePath);

    if (!file.is_open()) {
        cout << "Cannot save products to file: " << filePath << endl;
        return;
    }

    for (const Product& product : products) {
        file << product.toFileLine() << endl;
    }

    file.close();
}

vector<Order> FileManager::loadOrders(const string& filePath) {
    vector<Order> orders;
    ifstream file(filePath);

    if (!file.is_open()) {
        return orders;
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            Order order = Order::fromFileLine(line);
            if (order.getOrderId() != 0) {
                orders.push_back(order);
            }
        }
    }

    file.close();
    return orders;
}

void FileManager::saveOrders(const string& filePath, const vector<Order>& orders) {
    ofstream file(filePath);

    if (!file.is_open()) {
        cout << "Cannot save orders to file: " << filePath << endl;
        return;
    }

    for (const Order& order : orders) {
        file << order.toFileLine() << endl;
    }

    file.close();
}

InteractionTable FileManager::loadInteractions(const string& filePath) {
    InteractionTable interactions;
    ifstream file(filePath);

    if (!file.is_open()) {
        return interactions;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        vector<string> parts = splitString(line, '|');
        if (parts.size() != 4) {
            continue;
        }

        try {
            int customerId = stoi(parts[0]);
            int productId = stoi(parts[1]);
            int viewCount = stoi(parts[2]);
            int purchaseCount = stoi(parts[3]);
            interactions[customerId][productId] = Interaction(customerId, productId, viewCount, purchaseCount);
        } catch (...) {
            // Ignore invalid rows instead of stopping the whole program.
        }
    }

    file.close();
    return interactions;
}

void FileManager::saveInteractions(const string& filePath, const InteractionTable& interactions) {
    ofstream file(filePath);

    if (!file.is_open()) {
        cout << "Cannot save interactions to file: " << filePath << endl;
        return;
    }

    for (const auto& customerPair : interactions) {
        for (const auto& productPair : customerPair.second) {
            file << productPair.second.toFileLine() << endl;
        }
    }

    file.close();
}

vector<Product> FileManager::createSampleProducts() {
    vector<Product> products;
    products.push_back(Product(1, "Laptop Dell Inspiron", "Electronics", 15000000, 9, 10, 3));
    products.push_back(Product(2, "Portable Fan JisuLife", "Accessories", 370000, 46, 15, 11));
    products.push_back(Product(3, "Mouse Logitech M650", "Accessories", 750000, 20, 12, 4));
    products.push_back(Product(4, "Haru Matcha Powder", "Lifestyle", 250000, 8, 20, 6));
    products.push_back(Product(5, "Ergonomic Chair HyperWork", "Furniture", 2500000, 12, 5, 1));
    products.push_back(Product(6, "Study Desk", "Furniture", 1800000, 15, 4, 1));
    products.push_back(Product(7, "Water Bottle Lock&Lock", "Lifestyle", 250000, 40, 9, 3));
    products.push_back(Product(8, "Backpack Lifestyle", "Lifestyle", 450000, 25, 12, 5));
    products.push_back(Product(9, "Laptop Stand Aluminum", "Accessories", 490000, 18, 7, 2));
    products.push_back(Product(10, "Desk Lamp LED", "Furniture", 390000, 16, 6, 2));
    return products;
}
