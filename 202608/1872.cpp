class Solution {
public:
  int stoneGameVIII(vector<int> &stones) {
    int n = stones.size();
    vector<int> ps(n + 1);
    for (int i = 0; i < n; ++i) {
      ps[i + 1] = ps[i] + stones[i];
    }
    vector<int> dp(n + 1);
    dp[n] = ps[n];
    int ma = dp[n];
    for (int i = n - 1; i >= 0; --i) {
      dp[i] = ma;
      ma = max(ma, ps[i] - dp[i]);
    }

    return dp[1];
  }
};
