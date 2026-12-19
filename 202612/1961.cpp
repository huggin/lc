class Solution {
public:
  bool isPrefixString(string s, vector<string> &words) {
    int n = s.size();
    int m = 0;
    int j = -1;
    for (int i = 0; i < words.size(); ++i) {
      m += words[i].size();
      if (m == n) {
        j = i;
        break;
      } else if (m > n) {
        return false;
      }
    }
    vector<int> visited(j + 1);
    int k = 0;
    for (int i = 0; i <= j; ++i) {
      auto it = s.find(words[i], k);
      if (it == k) {
        k += words[i].size();
      } else if (it == string::npos) {
        return false;
      }
    }
    return k == n;
  }
};
