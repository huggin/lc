class Solution {
public:
  int minDeletion(string s, int k) {
    int cnt[26] = {0};
    for (int i = 0; i < s.size(); ++i) {
      ++cnt[s[i] - 'a'];
    }
    sort(cnt, cnt + 26);
    int ans = 0;
    for (int i = 25; i >= 0; --i) {
      if (cnt[i] > 0) {
        --k;
      }
      if (k < 0) {
        ans += cnt[i];
      }
    }
    return ans;
  }
};
