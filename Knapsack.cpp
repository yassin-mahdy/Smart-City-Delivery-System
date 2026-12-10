#include "Knapsack.h"

#include <algorithm>
#include <vector>

KnapsackResult Knapsack::run(const std::vector<Order>& orders, int capacity) {
    KnapsackResult result;
    result.totalWeight = 0;
    result.maximumProfit = 0;

    int n = (int)orders.size();

    // Nothing to load.
    if (n == 0 || capacity <= 0) {
        return result;
    }

    // Step 1: dp[i][w] = best profit using the first i orders with capacity w.
    std::vector<std::vector<int> > dp(n + 1, std::vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; i++) {
        int wt = orders[i - 1].weight;
        int pr = orders[i - 1].profit;

        for (int w = 0; w <= capacity; w++) {
            // Option 1: skip order i.
            dp[i][w] = dp[i - 1][w];

            // Option 2: take order i completely (0/1: no partial orders).
            if (wt >= 0 && wt <= w && dp[i - 1][w - wt] + pr > dp[i][w]) {
                dp[i][w] = dp[i - 1][w - wt] + pr;
            }
        }
    }

    result.maximumProfit = dp[n][capacity];

    // Step 2: Reconstruct selected orders by walking the table backwards.
    int w = capacity;
    for (int i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            result.selectedOrderIndices.push_back(i - 1);
            w -= orders[i - 1].weight;
            result.totalWeight += orders[i - 1].weight;
        }
    }

    // Report orders in input order.
    std::reverse(result.selectedOrderIndices.begin(), result.selectedOrderIndices.end());

    return result;
}
