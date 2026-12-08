class Solution {
public:
  int minimumAverageDifference(vector<int> &nums) {
    int n = nums.size();
    if (n == 1)
      return 0;
    long long right = accumulate(nums.begin() + 1, nums.end(), 0LL);
    long long left = nums[0];
    long long val = abs(left - right / (n - 1));
    int ans = 0;
    for (int i = 1; i < n; ++i) {
      left += nums[i];
      right -= nums[i];
      long long lf = 0;
      if (left != 0) {
        lf = left / (i + 1);
      }
      long long rt = 0;
      if (right != 0) {
        rt = right / (n - 1 - i);
      }
      if (abs(lf - rt) < val) {
        val = abs(lf - rt);
        ans = i;
      }
    }
    return ans;
  }
};
