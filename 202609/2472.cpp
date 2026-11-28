class Solution {
public:
  int maxPalindromes(string s, int K) {
    int n = s.size();
    vector<vector<int>> good(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
      good[i][i] = 1;
    }
    for (int k = 1; k <= n; ++k) {
      for (int i = 0; i + k < n; ++i) {
        int j = i + k;
        if (s[i] == s[j] && (i + 1 == j || good[i + 1][j - 1] == 1)) {
          good[i][j] = 1;
        }
      }
    }
    vector<int> dp(n, -1);
    function<int(int)> f = [&](int i) {
      if (i == n)
        return 0;
      if (dp[i] != -1)
        return dp[i];
      int &ans = dp[i];
      ans = f(i + 1);
      for (int j = K; i + j - 1 < n; ++j) {
        if (good[i][i + j - 1]) {
          ans = max(ans, 1 + f(i + j));
        }
      }
      return ans;
    };
    return f(0);
  }
};
