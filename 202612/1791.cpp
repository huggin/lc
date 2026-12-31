class Solution {
public:
  int findCenter(vector<vector<int>> &edges) {
    unordered_map<int, int> nodes;
    for (const auto &e : edges) {
      if (++nodes[e[0]] > 1)
        return e[0];
      if (++nodes[e[1]] > 1)
        return e[1];
    }
    return -1;
  }
};
