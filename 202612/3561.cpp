class Solution {
public:
  string resultingString(string s) {
    vector<char> vc;
    for (char c : s) {
      if (!vc.empty()) {
        char c2 = vc.back();
        if (c + 1 == c2 || c - 1 == c2 || c == 'a' && c2 == 'z' ||
            c == 'z' && c2 == 'a') {
          vc.pop_back();
        } else {
          vc.push_back(c);
        }
      } else {
        vc.push_back(c);
      }
    }
    return string(vc.begin(), vc.end());
  }
};
