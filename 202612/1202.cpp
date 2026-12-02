class Solution {
public:
  string smallestStringWithSwaps(string s, vector<vector<int>> &pairs) {
    int n = s.size();
    vector<int> adj[n];
    for (const auto &pair : pairs) {
      adj[pair[0]].push_back(pair[1]);
      adj[pair[1]].push_back(pair[0]);
    }
    vector<int> visited(n);
    queue<int> q;
    for (int i = 0; i < n; ++i) {
      if (!visited[i]) {
        vector<int> group;
        visited[i] = 1;
        q.push(i);
        while (!q.empty()) {
          int u = q.front();
          group.push_back(u);
          q.pop();
          for (int j : adj[u]) {
            if (!visited[j]) {
              visited[j] = 1;
              q.push(j);
            }
          }
        }
        string t;
        for (int j : group) {
          t.push_back(s[j]);
        }
        sort(t.begin(), t.end());
        sort(group.begin(), group.end());
        int k = 0;
        for (int j : group) {
          s[j] = t[k++];
        }
      }
    }
    return s;
  }
};
