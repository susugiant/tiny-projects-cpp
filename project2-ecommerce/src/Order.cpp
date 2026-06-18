#include "Order.hpp"
#include <ctime>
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

static string itemsToString(const vector<OrderItem>& items) {
    stringstream ss;
    for (size_t i = 0; i < items.size(); ++i) {
        ss << items[i].productId << ':' << items[i].quantity;
        if (i + 1 < items.size()) {
            ss << ',';
        }
    }
    return ss.str();
}

static vector<OrderItem> stringToItems(const string& text) {
    vector<OrderItem> result;
    if (text.empty()) {
        return result;
    }

    vector<string> pairs = splitString(text, ',');
    for (const string& pairText : pairs) {
        vector<string> pair = splitString(pairText, ':');
        if (pair.size() == 2) {
            try {
                result.push_back(OrderItem(stoi(pair[0]), stoi(pair[1])));
            } catch (...) {
                // Skip invalid order item data.
            }
        }
    }
    return result;
}

string getCurrentDateTime() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    stringstream ss;
    ss << put_time(localTime, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

Order::Order()
    : orderId(0), customerId(0), totalPrice(0.0), dateTime("") {}

Order::Order(int orderId, int customerId, const vector<OrderItem>& items,
             double totalPrice, const string& dateTime)
    : orderId(orderId), customerId(customerId), items(items),
      totalPrice(totalPrice), dateTime(dateTime) {}

int Order::getOrderId() const { return orderId; }
int Order::getCustomerId() const { return customerId; }
double Order::getTotalPrice() const { return totalPrice; }
string Order::getDateTime() const { return dateTime; }
const vector<OrderItem>& Order::getItems() const { return items; }

void Order::display() const {
    cout << "Order ID: " << orderId
         << " | Customer ID: " << customerId
         << " | Total: " << fixed << setprecision(0) << totalPrice
         << " | Date: " << dateTime << endl;

    cout << "Items: ";
    for (size_t i = 0; i < items.size(); ++i) {
        cout << "Product " << items[i].productId << " x" << items[i].quantity;
        if (i + 1 < items.size()) {
            cout << ", ";
        }
    }
    cout << endl;
}

string Order::toFileLine() const {
    stringstream ss;
    ss << orderId << '|'
       << customerId << '|'
       << itemsToString(items) << '|'
       << fixed << setprecision(0) << totalPrice << '|'
       << dateTime;
    return ss.str();
}

Order Order::fromFileLine(const string& line) {
    vector<string> parts = splitString(line, '|');
    if (parts.size() != 5) {
        return Order();
    }

    try {
        return Order(
            stoi(parts[0]),
            stoi(parts[1]),
            stringToItems(parts[2]),
            stod(parts[3]),
            parts[4]
        );
    } catch (...) {
        return Order();
    }
}
