class Solution {
public:
  int maxProfit(int n, vector<vector<int>> &edges, vector<int> &score) {
    vector<int> adj[n];
    array<int, 22> degree;
    const int MASK = (1 << n) - 1;
    for (int i = 0; i < edges.size(); ++i) {
      adj[edges[i][0]].push_back(edges[i][1]);
      ++degree[edges[i][1]];
    }
    unordered_map<int, int> dp;
    function<int(int, int)> f = [&](int mask, int finished) -> int {
      if (mask == MASK)
        return 0;
      int cnt = 0;
      for (int i = 0; i < n; ++i) {
        if (!(mask & (1 << i)) && !degree[i]) {
          ++cnt;
        }
      }
      if (cnt + finished == n) {
        vector<int> tmp;
        for (int i = 0; i < n; ++i) {
          if (!(mask & (1 << i))) {
            tmp.push_back(score[i]);
          }
        }
        sort(begin(tmp), end(tmp));
        int ans = 0;
        for (int i = 0; i < tmp.size(); ++i) {
          ans += tmp[i] * (finished + i + 1);
        }
        return ans;
      }
      if (dp.find(mask) != dp.end())
        return dp[mask];
      int &ans = dp[mask];
      ans = 0;
      for (int u = 0; u < n; ++u) {
        if (degree[u] == 0) {
          if (!(mask & (1 << u))) {
            auto degree2 = degree;
            for (int v : adj[u]) {
              --degree[v];
            }
            ans = max(ans, (finished + 1) * score[u] +
                               f(mask | (1 << u), finished + 1));
            degree = degree2;
          }
        }
      }
      return ans;
    };
    return f(0, 0);
  }
};
