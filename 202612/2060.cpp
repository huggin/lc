class Solution {
public:
  bool possiblyEquals(string s1, string s2) {
    int m = s1.size();
    int n = s2.size();
    vector<vector<unordered_map<int, char>>> dp(
        m + 1, vector<unordered_map<int, char>>(n + 1));
    function<char(int, int, int)> f = [&](int i, int j, int k) -> char {
      if (i == m && j == n) {
        return k == 0;
      }
      if (i > m || j > n || k > 1000 || k < -1000)
        return 0;
      if (dp[i][j].find(k) != dp[i][j].end())
        return dp[i][j][k];
      char &ans = dp[i][j][k];
      if (k > 0) {
        if (j == n)
          return ans = 0;
        else if (isdigit(s2[j])) {
          int d = s2[j] - '0';
          ans = f(i, j + 1, k - d);
          if (j + 1 < n && isdigit(s2[j + 1])) {
            d = d * 10 + s2[j + 1] - '0';
            ans |= f(i, j + 2, k - d);
            if (j + 2 < n && isdigit(s2[j + 2])) {
              d = d * 10 + s2[j + 2] - '0';
              ans |= f(i, j + 3, k - d);
            }
            return ans;
          }
        } else {
          return ans = f(i, j + 1, k - 1);
        }
      } else if (k < 0) {
        if (i == m)
          return ans = 0;
        else if (isdigit(s1[i])) {
          int d = s1[i] - '0';
          ans = f(i + 1, j, k + d);
          if (i + 1 < m && isdigit(s1[i + 1])) {
            d = d * 10 + s1[i + 1] - '0';
            ans |= f(i + 2, j, k + d);
            if (i + 2 < m && isdigit(s1[i + 2])) {
              d = d * 10 + s1[i + 2] - '0';
              ans |= f(i + 3, j, k + d);
            }
            return ans;
          }
        } else {
          return ans = f(i + 1, j, k + 1);
        }
      } else {
        if (isdigit(s1[i])) {
          int d = s1[i] - '0';
          ans = f(i + 1, j, d);
          if (i + 1 < m && isdigit(s1[i + 1])) {
            d = d * 10 + s1[i + 1] - '0';
            ans |= f(i + 2, j, d);
            if (i + 2 < m && isdigit(s1[i + 2])) {
              d = d * 10 + s1[i + 2] - '0';
              ans |= f(i + 3, j, d);
            }
          }
        } else if (isdigit(s2[j])) {
          int d = s2[j] - '0';
          ans = f(i, j + 1, -d);
          if (j + 1 < n && isdigit(s2[j + 1])) {
            d = d * 10 + s2[j + 1] - '0';
            ans |= f(i, j + 2, -d);
            if (j + 2 < n && isdigit(s2[j + 2])) {
              d = d * 10 + s2[j + 2] - '0';
              ans |= f(i, j + 3, -d);
            }
          }
        } else if (s1[i] != s2[j]) {
          return ans = 0;
        } else {
          ans = f(i + 1, j + 1, 0);
        }
      }
      return ans;
    };
    return f(0, 0, 0);
  }
};
