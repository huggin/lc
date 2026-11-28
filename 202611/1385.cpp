class Solution {
public:
  int findTheDistanceValue(vector<int> &arr1, vector<int> &arr2, int d) {
    int ans = 0;
    for (int a : arr1) {
      bool flag = true;
      for (int b : arr2) {
        if (abs(a - b) <= d) {
          flag = false;
          break;
        }
      }
      if (flag)
        ++ans;
    }
    return ans;
  }
};
