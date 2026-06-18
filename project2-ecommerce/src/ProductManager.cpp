#include "ProductManager.hpp"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <set>

using namespace std;

static string toLowerText(string text) {
    for (char& ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

ProductManager::ProductManager() {}
ProductManager::ProductManager(const vector<Product>& products) : products(products) {}

vector<Product>& ProductManager::getProducts() { return products; }
const vector<Product>& ProductManager::getProducts() const { return products; }
void ProductManager::setProducts(const vector<Product>& products) { this->products = products; }

Product* ProductManager::findProductById(int id) {
    for (Product& product : products) {
        if (product.getId() == id) {
            return &product;
        }
    }
    return nullptr;
}

const Product* ProductManager::findProductById(int id) const {
    for (const Product& product : products) {
        if (product.getId() == id) {
            return &product;
        }
    }
    return nullptr;
}

int ProductManager::getNextProductId() const {
    int maxId = 0;
    for (const Product& product : products) {
        if (product.getId() > maxId) {
            maxId = product.getId();
        }
    }
    return maxId + 1;
}

void ProductManager::addProduct(const Product& product) {
    products.push_back(product);
}

bool ProductManager::editProduct(int id, const string& name, const string& category,
                                 double price, int stock) {
    Product* product = findProductById(id);
    if (product == nullptr) {
        return false;
    }

    product->setName(name);
    product->setCategory(category);
    product->setPrice(price);
    product->setStock(stock);
    return true;
}

bool ProductManager::deleteProduct(int id) {
    for (auto it = products.begin(); it != products.end(); ++it) {
        if (it->getId() == id) {
            products.erase(it);
            return true;
        }
    }
    return false;
}

vector<Product> ProductManager::searchByKeyword(const string& keyword) const {
    vector<Product> result;
    string loweredKeyword = toLowerText(keyword);

    if (loweredKeyword.empty()) {
        return result;
    }

    for (const Product& product : products) {
        string loweredName = toLowerText(product.getName());
        string loweredCategory = toLowerText(product.getCategory());

        if (loweredName.find(loweredKeyword) != string::npos ||
            loweredCategory.find(loweredKeyword) != string::npos) {
            result.push_back(product);
        }
    }

    return result;
}

vector<Product> ProductManager::filterByCategory(const string& category) const {
    vector<Product> result;
    string loweredCategory = toLowerText(category);

    for (const Product& product : products) {
        if (toLowerText(product.getCategory()) == loweredCategory) {
            result.push_back(product);
        }
    }

    return result;
}

vector<string> ProductManager::getCategories() const {
    set<string> uniqueCategories;
    for (const Product& product : products) {
        uniqueCategories.insert(product.getCategory());
    }
    return vector<string>(uniqueCategories.begin(), uniqueCategories.end());
}

void ProductManager::displayProductList(const vector<Product>& productList) const {
    if (productList.empty()) {
        cout << "No products found.\n";
        return;
    }

    cout << "\n================ PRODUCT LIST ================\n";
    cout << left << setw(5) << "ID"
         << setw(28) << "Name"
         << setw(18) << "Category"
         << setw(14) << "Price"
         << setw(8) << "Stock"
         << setw(8) << "Views"
         << setw(8) << "Sold" << endl;
    cout << "--------------------------------------------------------------------------------\n";

    for (const Product& product : productList) {
        product.display();
    }
}

void ProductManager::displayProducts() const {
    displayProductList(products);
}
