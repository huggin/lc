class Solution {
public:
  vector<int> busiestServers(int k, vector<int> &arrival, vector<int> &load) {
    using PQ = priority_queue<pair<int, int>, vector<pair<int, int>>,
                              greater<pair<int, int>>>;
    PQ pq;
    set<int> servers;
    for (int i = 0; i < k; ++i) {
      servers.insert(i);
    }
    vector<int> cnt(k);
    for (int i = 0; i < arrival.size(); ++i) {
      while (!pq.empty() && pq.top().first <= arrival[i]) {
        servers.insert(pq.top().second);
        pq.pop();
      }
      if (servers.empty())
        continue;
      auto it = servers.lower_bound(i % k);
      if (it == servers.end()) {
        it = servers.lower_bound(0);
      }
      ++cnt[*it];
      pq.emplace(arrival[i] + load[i], *it);
      servers.erase(it);
    }
    vector<int> ans;
    int ma = *max_element(cnt.begin(), cnt.end());
    for (auto [k, v] : views::enumerate(cnt)) {
      if (v == ma)
        ans.push_back(k);
    }
    return ans;
  }
};
