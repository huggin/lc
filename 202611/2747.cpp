class Solution {
public:
  vector<int> countServers(int n, vector<vector<int>> &logs, int x,
                           vector<int> &queries) {
    sort(begin(logs), end(logs),
         [](const auto &l, const auto r) { return l[1] < r[1]; });
    vector<pair<int, int>> qe;
    for (int i = 0; i < queries.size(); ++i) {
      qe.emplace_back(queries[i], i);
    }
    sort(begin(qe), end(qe));
    vector<int> ans(queries.size());
    int m = logs.size();
    vector<int> used(n);
    int cnt = 0;
    int i = 0, j = 0;
    for (auto [q, k] : qe) {
      while (i < logs.size() && logs[i][1] <= q) {
        if (used[logs[i][0] - 1]++ == 0) {
          ++cnt;
        }
        ++i;
      }
      while (j < logs.size() && logs[j][1] < q - x) {
        if (--used[logs[j][0] - 1] == 0) {
          --cnt;
        }
        ++j;
      }
      ans[k] = n - cnt;
    }
    return ans;
  }
};
