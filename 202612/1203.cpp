class Solution {
public:
  vector<int> sortItems(int n, int m, vector<int> &group,
                        vector<vector<int>> &beforeItems) {
    unordered_set<int> groups[n];
    unordered_set<int> graph[n];
    int group_len = *max_element(group.begin(), group.end());
    vector<int> members[n];
    for (int i = 0; i < n; ++i) {
      if (group[i] != -1) {
        groups[group[i]].insert(i);
      } else {
        groups[++group_len].insert(i);
        group[i] = group_len;
      }
    }

    for (int i = 0; i < n; ++i) {
      for (int j : beforeItems[i]) {
        if (group[j] != group[i]) {
          graph[group[j]].insert(group[i]);
        } else {
          members[j].push_back(i);
        }
      }
    }

    vector<int> degree(n);
    for (int i = 0; i < n; ++i) {
      for (int j : graph[i]) {
        ++degree[j];
      }
    }
    vector<int> ans;
    queue<int> group_queue;

    for (int i = 0; i < n; ++i) {
      if (groups[i].empty())
        continue;
      if (degree[i] == 0) {
        group_queue.push(i);
      }
    }
    vector<int> visited(n);
    vector<int> temp;

    function<bool(int)> dfs = [&](int u) {
      visited[u] = 1;
      for (int v : members[u]) {
        if (visited[v] == 0) {
          dfs(v);
        } else {
          if (visited[v] == 1) {
            return false;
          }
        }
      }
      visited[u] = 2;
      temp.push_back(u);
      return true;
    };

    while (!group_queue.empty()) {
      int i = group_queue.front();
      group_queue.pop();
      visited.clear();
      for (int j : groups[i]) {
        if (visited[j] == 0) {
          if (!dfs(j))
            return {};
        }
      }

      copy(temp.rbegin(), temp.rend(), back_inserter(ans));
      temp.clear();
      for (int j : graph[i]) {
        if (--degree[j] == 0) {
          group_queue.push(j);
        }
      }
    }

    if (ans.size() == n)
      return ans;
    return {};
  }
};
