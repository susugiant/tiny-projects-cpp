#ifndef RECOMMENDATION_ENGINE_HPP
#define RECOMMENDATION_ENGINE_HPP

#include "Interaction.hpp"
#include "Product.hpp"
#include <vector>

struct Recommendation {
    Product product;
    double score;

    Recommendation() : product(), score(0.0) {}
    Recommendation(const Product& product, double score)
        : product(product), score(score) {}
};

class RecommendationEngine {
public:
    static std::vector<Recommendation> recommendTopN(
        const std::vector<Product>& products,
        const InteractionTable& interactions,
        int customerId,
        int topN
    );
};

#endif
