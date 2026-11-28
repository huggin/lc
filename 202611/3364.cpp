class Solution {
public:
  int minimumSumSubarray(vector<int> &nums, int l, int r) {
    int ans = INT_MAX;
    vector<int> ps{0};
    for (int i = 0; i < nums.size(); ++i) {
      ps.push_back(ps.back() + nums[i]);
    }
    for (int i = 0; i < nums.size(); ++i) {
      for (int j = i; j < nums.size(); ++j) {
        int v = ps[j + 1] - ps[i];
        if (j - i + 1 >= l && j - i + 1 <= r && v > 0) {
          ans = min(ans, v);
        }
      }
    }
    return ans == INT_MAX ? -1 : ans;
  }
};
