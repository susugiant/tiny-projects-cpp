#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <string>

class Product {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int stock;
    int viewCount;
    int purchaseCount;

public:
    Product();
    Product(int id, const std::string& name, const std::string& category,
            double price, int stock, int viewCount = 0, int purchaseCount = 0);

    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getStock() const;
    int getViewCount() const;
    int getPurchaseCount() const;

    void setName(const std::string& name);
    void setCategory(const std::string& category);
    void setPrice(double price);
    void setStock(int stock);

    bool isAvailable(int quantity = 1) const;
    void increaseViewCount(int amount = 1);
    void increasePurchaseCount(int amount = 1);
    bool reduceStock(int quantity);

    void display() const;
    std::string toFileLine() const;
    static Product fromFileLine(const std::string& line);
};

#endif
