class Solution {
public:
  long long minimumCost(vector<int> &nums, vector<int> &cost, int k) {
    int n = nums.size();
    vector<long long> presum(n + 1), precost(n + 1);
    for (int i = 0; i < n; ++i) {
      presum[i + 1] = presum[i] + nums[i];
      precost[i + 1] = precost[i] + cost[i];
    }
    vector<long long> dp(n);
    for (int i = n - 1; i >= 0; --i) {
      dp[i] = (presum[n] + k) * (precost[n] - precost[i]);
      for (int j = i + 1; j < n; ++j) {
        dp[i] = min(dp[i], presum[j] * (precost[j] - precost[i]) + dp[j] +
                               (precost[n] - precost[i]) * k);
      }
    }
    return dp[0];
  }
};
