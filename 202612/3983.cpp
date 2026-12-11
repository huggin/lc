class Solution {
public:
  bool canMakeSubsequence(string s, string t) {
    int n = s.size();
    int m = t.size();
    if (n > m)
      return false;
    if (n == 1)
      return true;
    int i = 0, j = 0;
    while (i < n && j < m) {
      if (s[i] == t[j]) {
        ++i;
      }
      ++j;
    }
    if (i == n)
      return true;
    vector<int> left(m, -1), right(m, -1);
    i = 0, j = 0;
    while (i < n && j < m) {
      if (s[i] == t[j]) {
        left[i++] = j;
      }
      ++j;
    }
    i = n - 1, j = m - 1;
    while (i >= 0 && j >= 0) {
      if (s[i] == t[j]) {
        right[i--] = j;
      }
      --j;
    }

    if (left[n - 2] >= 0 && left[n - 2] < m - 1 || right[1] > 0)
      return true;
    for (i = 0; i < n - 2; ++i) {
      if (left[i] != -1 && right[i + 2] != -1 && left[i] + 1 < right[i + 2]) {
        return true;
      }
    }
    return false;
  }
};
