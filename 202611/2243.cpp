class Solution {
public:
  string digitSum(string s, int k) {
    string t = s;
    while (t.size() > k) {
      string s;
      for (int i = 0; i < t.size(); i += k) {
        int temp = 0;
        for (int j = i; j < i + k && j < t.size(); ++j) {
          temp += t[j] - '0';
        }
        s += to_string(temp);
      }
      t = s;
    }
    return t;
  }
};
