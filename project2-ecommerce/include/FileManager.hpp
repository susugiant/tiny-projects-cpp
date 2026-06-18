#ifndef FILE_MANAGER_HPP
#define FILE_MANAGER_HPP

#include "Interaction.hpp"
#include "Order.hpp"
#include "Product.hpp"
#include <string>
#include <vector>

class FileManager {
public:
    static std::vector<Product> loadProducts(const std::string& filePath);
    static void saveProducts(const std::string& filePath, const std::vector<Product>& products);

    static std::vector<Order> loadOrders(const std::string& filePath);
    static void saveOrders(const std::string& filePath, const std::vector<Order>& orders);

    static InteractionTable loadInteractions(const std::string& filePath);
    static void saveInteractions(const std::string& filePath, const InteractionTable& interactions);

    static std::vector<Product> createSampleProducts();
};

#endif
