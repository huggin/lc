class Solution {
public:
  vector<bool> friendRequests(int n, vector<vector<int>> &restrictions,
                              vector<vector<int>> &requests) {
    vector<int> parent(n);
    std::iota(parent.begin(), parent.end(), 0);
    vector<int> count(n, 1);

    auto id = [&](int i) {
      while (parent[i] != i) {
        parent[i] = parent[parent[i]];
        i = parent[i];
      }
      return i;
    };

    auto merge = [&](int i, int j) {
      int u = id(i), v = id(j);
      if (u == v)
        return true;
      for (const auto &res : restrictions) {
        int u2 = id(res[0]), v2 = id(res[1]);
        if (u2 == u && v2 == v || u2 == v && v2 == u)
          return false;
      }
      if (count[u] < count[v]) {
        parent[u] = v;
        count[v] += count[u];
      } else {
        parent[v] = u;
        count[u] += count[v];
      }
      return true;
    };

    vector<bool> ans;
    for (const auto &req : requests) {
      ans.push_back(merge(req[0], req[1]));
    }
    return ans;
  }
};
