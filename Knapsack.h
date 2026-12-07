#ifndef KNAPSACK_H
#define KNAPSACK_H

#include "GraphTypes.h"

struct KnapsackResult {
    std::vector<int> selectedOrderIndices;
    int totalWeight;
    int maximumProfit;
};

class Knapsack {
public:
    // Solves the 0/1 Knapsack problem using dynamic programming.
    KnapsackResult run(const std::vector<Order>& orders, int capacity);
};

#endif
