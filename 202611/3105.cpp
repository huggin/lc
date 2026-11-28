class Solution {
public:
  int longestMonotonicSubarray(vector<int> &nums) {
    int ans = 0;
    int last = -1;
    int curr = 0;
    for (int i = 0; i < nums.size(); ++i) {
      if (nums[i] > last) {
        ++curr;
      } else {
        curr = 1;
      }
      last = nums[i];
      ans = max(ans, curr);
    }

    last = 51;
    curr = 0;
    for (int i = 0; i < nums.size(); ++i) {
      if (nums[i] < last) {
        ++curr;
      } else {
        curr = 1;
      }
      last = nums[i];
      ans = max(ans, curr);
    }
    return ans;
  }
};
