class Solution {
  vector<string> ans;
  string curr;
  int n;
  void f(int k) {
    if (curr.size() == 2 * n) {
      if (k == 0)
        ans.push_back(curr);
      return;
    }
    if (k < n) {
      curr.push_back('(');
      f(k + 1);
      curr.pop_back();
    }
    if (k > 0) {
      curr.push_back(')');
      f(k - 1);
      curr.pop_back();
    }
  }

public:
  vector<string> generateParenthesis(int n) {
    this->n = n;
    f(0);
    return ans;
  }
};
