class Solution {
public:
  vector<vector<int>> validArrangement(vector<vector<int>> &pairs) {
    unordered_map<int, vector<int>> g;
    unordered_map<int, int> in, out;
    for (const auto &pair : pairs) {
      g[pair[0]].push_back(pair[1]);
      ++in[pair[0]];
      ++out[pair[1]];
    }
    vector<int> path;
    stack<int> s;
    int start = pairs[0][0];
    for (auto [k, v] : in) {
      if (v > out[k]) {
        start = k;
        break;
      }
    }
    s.push(start);
    while (!s.empty()) {
      int v = s.top();
      if (!g[v].empty()) {
        int u = g[v].back();
        g[v].pop_back();
        s.push(u);
      } else {
        path.push_back(s.top());
        s.pop();
      }
    }

    vector<vector<int>> ans;
    for (int i = path.size() - 1; i > 0; --i) {
      ans.emplace_back(vector{path[i], path[i - 1]});
    }
    return ans;
  }
};
