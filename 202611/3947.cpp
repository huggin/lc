class Solution {
public:
  int maximumSaleItems(vector<vector<int>> &items, int budget) {
    unordered_map<int, int> factors;
    int n = items.size();
    int mf = 0;
    int low = 1e9 + 7;
    for (int i = 0; i < n; ++i) {
      ++factors[items[i][0]];
      mf = max(mf, items[i][0]);
      low = min(low, items[i][1]);
    }
    vector<int> bonus(n);
    unordered_map<int, int> seen;
    for (int i = 0; i < n; ++i) {
      if (seen.find(items[i][0]) != seen.end()) {
        bonus[i] = seen[items[i][0]];
      } else {
        bonus[i] = factors[items[i][0]] - 1;
        int j = items[i][0] * 2;
        while (j <= mf) {
          if (factors.find(j) != factors.end()) {
            bonus[i] += factors[j];
          }
          j += items[i][0];
        }
        seen[items[i][0]] = bonus[i];
      }
    }
    vector<pair<long long, int>> cans;
    for (int i = 0; i < n; ++i) {
      if (items[i][1] >= 2 * low) {
        continue;
      }
      cans.emplace_back(items[i][1], bonus[i]);
    }
    sort(cans.begin(), cans.end());
    int ans = 0;
    for (const auto [p, q] : cans) {
      if (budget >= p * q) {
        ans += q * 2;
        budget -= p * q;
      } else {
        int buy = budget / p;
        budget -= buy * p;
        ans += buy * 2;
        break;
      }
    }
    ans += budget / low;
    return ans;
  }
};
