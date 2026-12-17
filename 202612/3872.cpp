class Solution {
public:
  int longestArithmetic(vector<int> &nums) {
    int n = nums.size();
    if (n <= 3)
      return 3;
    vector<int> left(n, 2), right(n, 2);
    left[0] = right[n - 1] = 1;
    for (int i = 2; i < n; ++i) {
      if (nums[i - 1] - nums[i - 2] == nums[i] - nums[i - 1]) {
        left[i] = left[i - 1] + 1;
      }
    }
    for (int i = n - 3; i >= 0; --i) {
      if (nums[i] - nums[i + 1] == nums[i + 1] - nums[i + 2]) {
        right[i] = right[i + 1] + 1;
      }
    }
    int ans = max({3, left[n - 1], right[0]});
    for (int i = 0; i < n - 1; ++i) {
      ans = max(ans, left[i] + 1);
    }
    for (int i = n - 1; i > 0; --i) {
      ans = max(ans, right[i] + 1);
    }
    for (int i = 1; i < n - 1; ++i) {
      if (i == 1) {
        if ((nums[i + 2] - nums[i + 1]) * 2 == nums[i + 1] - nums[i - 1]) {
          ans = max(ans, left[i - 1] + right[i + 1] + 1);
        }
      } else if (i == n - 2) {
        if ((nums[i - 1] - nums[i - 2]) * 2 == nums[i + 1] - nums[i - 1]) {
          ans = max(ans, left[i - 1] + right[i + 1] + 1);
        }
      } else {
        if (nums[i - 1] - nums[i - 2] == nums[i + 2] - nums[i + 1] &&
            (nums[i - 1] - nums[i - 2]) * 2 == nums[i + 1] - nums[i - 1]) {
          ans = max(ans, left[i - 1] + right[i + 1] + 1);
        } else if ((nums[i - 1] - nums[i - 2]) * 2 ==
                   nums[i + 1] - nums[i - 1]) {
          ans = max(ans, left[i - 1] + 2);
        } else if ((nums[i + 2] - nums[i + 1]) * 2 ==
                   nums[i + 1] - nums[i - 1]) {
          ans = max(ans, right[i + 1] + 2);
        }
      }
    }
    return ans;
  }
};
