#ifndef ORDER_HPP
#define ORDER_HPP

#include <string>
#include <vector>

struct OrderItem {
    int productId;
    int quantity;

    OrderItem(int productId = 0, int quantity = 0)
        : productId(productId), quantity(quantity) {}
};

class Order {
private:
    int orderId;
    int customerId;
    std::vector<OrderItem> items;
    double totalPrice;
    std::string dateTime;

public:
    Order();
    Order(int orderId, int customerId, const std::vector<OrderItem>& items,
          double totalPrice, const std::string& dateTime);

    int getOrderId() const;
    int getCustomerId() const;
    double getTotalPrice() const;
    std::string getDateTime() const;
    const std::vector<OrderItem>& getItems() const;

    void display() const;
    std::string toFileLine() const;
    static Order fromFileLine(const std::string& line);
};

std::string getCurrentDateTime();

#endif
