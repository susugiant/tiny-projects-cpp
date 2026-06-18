#ifndef PRODUCT_MANAGER_HPP
#define PRODUCT_MANAGER_HPP

#include "Product.hpp"
#include <string>
#include <vector>

class ProductManager {
private:
    std::vector<Product> products;

public:
    ProductManager();
    ProductManager(const std::vector<Product>& products);

    std::vector<Product>& getProducts();
    const std::vector<Product>& getProducts() const;
    void setProducts(const std::vector<Product>& products);

    Product* findProductById(int id);
    const Product* findProductById(int id) const;

    int getNextProductId() const;
    void addProduct(const Product& product);
    bool editProduct(int id, const std::string& name, const std::string& category,
                     double price, int stock);
    bool deleteProduct(int id);

    std::vector<Product> searchByKeyword(const std::string& keyword) const;
    std::vector<Product> filterByCategory(const std::string& category) const;
    std::vector<std::string> getCategories() const;

    void displayProducts() const;
    void displayProductList(const std::vector<Product>& productList) const;
};

#endif
