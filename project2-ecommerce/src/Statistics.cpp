#include "Statistics.hpp"
#include <algorithm>

using namespace std;

vector<Product> Statistics::getMostViewedProducts(const vector<Product>& products, int topN) {
    vector<Product> result = products;

    sort(result.begin(), result.end(), [](const Product& a, const Product& b) {
        return a.getViewCount() > b.getViewCount();
    });

    if ((int)result.size() > topN) {
        result.resize(topN);
    }
    return result;
}

vector<Product> Statistics::getBestSellingProducts(const vector<Product>& products, int topN) {
    vector<Product> result = products;

    sort(result.begin(), result.end(), [](const Product& a, const Product& b) {
        return a.getPurchaseCount() > b.getPurchaseCount();
    });

    if ((int)result.size() > topN) {
        result.resize(topN);
    }
    return result;
}

vector<pair<int, int>> Statistics::getActiveUsers(const InteractionTable& interactions, int topN) {
    vector<pair<int, int>> result;

    for (const auto& customerPair : interactions) {
        int customerId = customerPair.first;
        int totalActions = 0;

        for (const auto& productPair : customerPair.second) {
            const Interaction& interaction = productPair.second;
            totalActions += interaction.viewCount + interaction.purchaseCount;
        }

        result.push_back(make_pair(customerId, totalActions));
    }

    sort(result.begin(), result.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second > b.second;
    });

    if ((int)result.size() > topN) {
        result.resize(topN);
    }
    return result;
}
