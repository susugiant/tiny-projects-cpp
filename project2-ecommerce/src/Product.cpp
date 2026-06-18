#include "Product.hpp"
#include <iomanip>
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

Product::Product()
    : id(0), name(""), category(""), price(0.0), stock(0), viewCount(0), purchaseCount(0) {}

Product::Product(int id, const string& name, const string& category,
                 double price, int stock, int viewCount, int purchaseCount)
    : id(id), name(name), category(category), price(price), stock(stock),
      viewCount(viewCount), purchaseCount(purchaseCount) {}

int Product::getId() const { return id; }
string Product::getName() const { return name; }
string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
int Product::getViewCount() const { return viewCount; }
int Product::getPurchaseCount() const { return purchaseCount; }

void Product::setName(const string& name) { this->name = name; }
void Product::setCategory(const string& category) { this->category = category; }
void Product::setPrice(double price) { this->price = price; }
void Product::setStock(int stock) { this->stock = stock; }

bool Product::isAvailable(int quantity) const {
    return quantity > 0 && stock >= quantity;
}

void Product::increaseViewCount(int amount) {
    if (amount > 0) {
        viewCount += amount;
    }
}

void Product::increasePurchaseCount(int amount) {
    if (amount > 0) {
        purchaseCount += amount;
    }
}

bool Product::reduceStock(int quantity) {
    if (!isAvailable(quantity)) {
        return false;
    }
    stock -= quantity;
    return true;
}

void Product::display() const {
    cout << left << setw(5) << id
         << setw(28) << name
         << setw(18) << category
         << setw(14) << fixed << setprecision(0) << price
         << setw(8) << stock
         << setw(8) << viewCount
         << setw(8) << purchaseCount << endl;
}

string Product::toFileLine() const {
    stringstream ss;
    ss << id << '|'
       << name << '|'
       << category << '|'
       << fixed << setprecision(0) << price << '|'
       << stock << '|'
       << viewCount << '|'
       << purchaseCount;
    return ss.str();
}

Product Product::fromFileLine(const string& line) {
    vector<string> parts = splitString(line, '|');
    if (parts.size() != 7) {
        return Product();
    }

    try {
        return Product(
            stoi(parts[0]),
            parts[1],
            parts[2],
            stod(parts[3]),
            stoi(parts[4]),
            stoi(parts[5]),
            stoi(parts[6])
        );
    } catch (...) {
        return Product();
    }
}
