class Solution {
public:
  int secondHighest(string s) {
    int cnt[10] = {0};
    for (char c : s) {
      if (isdigit(c))
        cnt[c - '0'] = 1;
    }

    bool second = false;
    for (int i = 9; i >= 0; --i) {
      if (cnt[i]) {
        if (second)
          return i;
        else
          second = true;
      }
    }
    return -1;
  }
};
