#ifndef INTERACTION_HPP
#define INTERACTION_HPP

#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Interaction {
    int customerId;
    int productId;
    int viewCount;
    int purchaseCount;

    Interaction(int customerId = 0, int productId = 0, int viewCount = 0, int purchaseCount = 0)
        : customerId(customerId), productId(productId), viewCount(viewCount), purchaseCount(purchaseCount) {}

    std::string toFileLine() const {
        std::stringstream ss;
        ss << customerId << '|' << productId << '|' << viewCount << '|' << purchaseCount;
        return ss.str();
    }
};

using InteractionTable = std::map<int, std::map<int, Interaction>>;

#endif
