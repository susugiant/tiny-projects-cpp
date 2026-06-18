#include "RecommendationEngine.hpp"
#include <algorithm>
#include <set>

using namespace std;

static const Product* findProductById(const vector<Product>& products, int productId) {
    for (const Product& product : products) {
        if (product.getId() == productId) {
            return &product;
        }
    }
    return nullptr;
}

vector<Recommendation> RecommendationEngine::recommendTopN(
    const vector<Product>& products,
    const InteractionTable& interactions,
    int customerId,
    int topN
) {
    vector<Recommendation> recommendations;
    set<string> viewedCategories;
    set<string> purchasedCategories;
    bool hasUserHistory = false;

    auto customerIt = interactions.find(customerId);
    if (customerIt != interactions.end()) {
        for (const auto& productPair : customerIt->second) {
            const Interaction& interaction = productPair.second;
            const Product* product = findProductById(products, interaction.productId);

            if (product != nullptr) {
                if (interaction.viewCount > 0) {
                    viewedCategories.insert(product->getCategory());
                    hasUserHistory = true;
                }
                if (interaction.purchaseCount > 0) {
                    purchasedCategories.insert(product->getCategory());
                    hasUserHistory = true;
                }
            }
        }
    }

    for (const Product& product : products) {
        if (product.getStock() <= 0) {
            continue; // It is not useful to recommend a product that cannot be bought.
        }

        int viewCount = 0;
        int purchaseCount = 0;
        double categoryBonus = 0.0;

        if (hasUserHistory && customerIt != interactions.end()) {
            auto productIt = customerIt->second.find(product.getId());
            if (productIt != customerIt->second.end()) {
                viewCount = productIt->second.viewCount;
                purchaseCount = productIt->second.purchaseCount;
            }

            // Purchasing is stronger evidence than viewing, so it receives a higher bonus.
            if (purchasedCategories.count(product.getCategory()) > 0) {
                categoryBonus = 2.0;
            } else if (viewedCategories.count(product.getCategory()) > 0) {
                categoryBonus = 1.0;
            }
        } else {
            // New customers do not have personal history yet, so global popularity is used.
            viewCount = product.getViewCount();
            purchaseCount = product.getPurchaseCount();
        }

        double score = viewCount * 0.2 + purchaseCount * 0.8 + categoryBonus;
        recommendations.push_back(Recommendation(product, score));
    }

    sort(recommendations.begin(), recommendations.end(),
         [](const Recommendation& a, const Recommendation& b) {
             if (a.score == b.score) {
                 if (a.product.getPurchaseCount() == b.product.getPurchaseCount()) {
                     return a.product.getViewCount() > b.product.getViewCount();
                 }
                 return a.product.getPurchaseCount() > b.product.getPurchaseCount();
             }
             return a.score > b.score;
         });

    if (topN < 0) {
        topN = 0;
    }
    if ((int)recommendations.size() > topN) {
        recommendations.resize(topN);
    }

    return recommendations;
}
