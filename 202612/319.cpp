class Solution {
public:
  int bulbSwitch(int n) {
    int ans = 0;
    int cnt = 1;
    int curr = 1;
    while (cnt <= n) {
      ans++;
      curr += 2;
      cnt += curr;
    }
    return ans;
  }
};
