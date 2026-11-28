class Solution {
public:
  vector<int> assignTasks(vector<int> &servers, vector<int> &tasks) {
    using PQ = priority_queue<pair<int, int>, vector<pair<int, int>>,
                              greater<pair<int, int>>>;
    using TQ = priority_queue<tuple<long long, int, int>,
                              vector<tuple<long long, int, int>>,
                              greater<tuple<long long, int, int>>>;
    PQ sq;
    TQ tq;
    for (auto [i, w] : views::enumerate(servers)) {
      sq.emplace(w, i);
    }
    int n = tasks.size();
    vector<int> ans(n);
    for (int i = 0; i < tasks.size(); ++i) {
      while (!tq.empty()) {
        auto [t, w, j] = tq.top();
        if (t <= i) {
          tq.pop();
          sq.emplace(w, j);
        } else {
          break;
        }
      }
      if (!sq.empty()) {
        const auto [w, j] = sq.top();
        sq.pop();
        ans[i] = j;
        tq.emplace(i + tasks[i], w, j);
      } else {
        const auto [t, w, j] = tq.top();
        tq.pop();
        ans[i] = j;
        tq.emplace(t + tasks[i], w, j);
      }
    }
    return ans;
  }
};
