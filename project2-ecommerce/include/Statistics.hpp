#ifndef STATISTICS_HPP
#define STATISTICS_HPP

#include "Interaction.hpp"
#include "Product.hpp"
#include <vector>

class Statistics {
public:
    static std::vector<Product> getMostViewedProducts(const std::vector<Product>& products, int topN);
    static std::vector<Product> getBestSellingProducts(const std::vector<Product>& products, int topN);
    static std::vector<std::pair<int, int>> getActiveUsers(const InteractionTable& interactions, int topN);
};

#endif
