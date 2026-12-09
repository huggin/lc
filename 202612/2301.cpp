class Solution {
public:
  bool matchReplacement(string s, string sub, vector<vector<char>> &mappings) {
    unordered_map<char, unordered_set<char>> mc;
    for (const auto &m : mappings) {
      mc[m[0]].insert(m[1]);
    }
    int n = s.size();
    int m = sub.size();
    if (m > n)
      return false;
    int j = 0;
    for (int i = 0; i <= n - m; ++i) {
      bool flag = false;
      for (j = 0; j < m; ++j) {
        if (s[i + j] != sub[j] &&
            mc[sub[j]].find(s[i + j]) == mc[sub[j]].end()) {
          break;
        }
      }
      if (j == m)
        return true;
    }
    return false;
  }
};
