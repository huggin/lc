class Solution {
public:
  int countPyramids(vector<vector<int>> &grid) {
    auto f = [&]() {
      int m = grid.size();
      int n = grid[0].size();
      vector<vector<int>> dp(m, vector<int>(n));
      for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
          if (i + 1 < m && j - 1 >= 0 && j + 1 < n && grid[i][j] &&
              grid[i + 1][j - 1] && grid[i + 1][j] && grid[i + 1][j + 1]) {
            dp[i][j] = 1;
          }
        }
      }
      for (int i = m - 3; i >= 0; --i) {
        for (int j = 0; j < n; ++j) {
          if (dp[i][j] == 0)
            continue;
          if (j - 1 >= 0 && j + 1 < n && dp[i + 1][j - 1] && dp[i + 1][j + 1]) {
            dp[i][j] = min(dp[i + 1][j - 1], dp[i + 1][j + 1]) + 1;
          }
        }
      }
      int ans = 0;
      for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
          ans += dp[i][j];
        }
      }
      return ans;
    };

    int ans = f();
    reverse(grid.begin(), grid.end());
    return ans + f();
  }
};
