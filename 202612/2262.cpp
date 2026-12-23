class Solution {
public:
  long long appealSum(string s) {
    int n = s.size();
    vector<vector<int>> dp(n, vector<int>(26));
    dp[0][s[0] - 'a'] = 1;
    long long ans = 1;
    for (int i = 1; i < n; ++i) {
      for (int j = 0; j < 26; ++j) {
        char c = 'a' + j;
        if (c != s[i])
          dp[i][j] = dp[i - 1][j];
        else
          dp[i][j] = i + 1;
        ans += dp[i][j];
      }
    }
    return ans;
  }
};
