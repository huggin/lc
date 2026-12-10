class Solution {
public:
  vector<int> arrayChange(vector<int> &nums, vector<vector<int>> &operations) {
    int n = nums.size();
    vector<int> ans(n);
    unordered_map<int, vector<int>> m;
    for (const auto [k, v] : views::enumerate(nums)) {
      m[v].push_back(k);
    }
    for (const auto &op : operations) {
      int a = op[0], b = op[1];

      if (m[a].size() < m[b].size()) {
        copy(m[a].begin(), m[a].end(), back_inserter(m[b]));
      } else {
        copy(m[b].begin(), m[b].end(), back_inserter(m[a]));
        m[b] = std::move(m[a]);
      }
      m[a].clear();
    }
    for (const auto &[k, v] : m) {
      for (int i : v) {
        ans[i] = k;
      }
    }
    return ans;
  }
};
