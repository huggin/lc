class Solution {
public:
  long long maxProduct(vector<int> &nums) {
    sort(nums.begin(), nums.end());
    long long ans = 1LL * nums[0] * nums[1] * 100000;
    ans = max(ans, 1LL * nums[0] * nums[1] * (-100000));
    ans = max(ans, 1LL * nums[0] * nums.back() * 100000);
    ans = max(ans, 1LL * nums[0] * nums.back() * (-100000));
    ans = max(ans, 1LL * nums.back() * nums[nums.size() - 2] * 100000);
    ans = max(ans, 1LL * nums.back() * nums[nums.size() - 2] * (-100000));
    return ans;
  }
};
