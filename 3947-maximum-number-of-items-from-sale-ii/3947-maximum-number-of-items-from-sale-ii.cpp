
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {

        int n = items.size();

        int maxFactor = 0;
        long long minPrice = LLONG_MAX;

        for (auto &item : items) {
            maxFactor = max(maxFactor, item[0]);
            minPrice = min(minPrice, (long long)item[1]);
        }

        // Frequency of each factor
        vector<int> freq(maxFactor + 1, 0);

        for (auto &item : items) {
            freq[item[0]]++;
        }

        // Count all divisible factors
        vector<int> total(maxFactor + 1, 0);

        for (int f = 1; f <= maxFactor; f++) {
            for (int multiple = f;
                 multiple <= maxFactor;
                 multiple += f) {

                total[f] += freq[multiple];
            }
        }

        // Collect profitable special purchases
        vector<pair<int, int>> candidates;

        for (auto &item : items) {

            int factor = item[0];
            int price = item[1];

            int gain = total[factor] - 1;

            // Corrected condition
            if (gain > 0 && price < 2LL * minPrice) {
                candidates.push_back({price, gain});
            }
        }

        // Cheapest special purchases first
        sort(candidates.begin(), candidates.end());

        long long remaining = budget;
        long long ans = 0;

        for (auto &[price, gain] : candidates) {

            long long take = min(
                (long long)gain,
                remaining / price
            );

            ans += 2 * take;
            remaining -= take * price;
        }

        // Buy cheapest ordinary items with remaining budget
        ans += remaining / minPrice;

        return (int)ans;
    }
};
