class Solution {
  string s;
  int idx;

  set<string> item() {
    set<string> ans;
    if (s[idx] == '{') {
      ++idx;
      ans = expr();
    } else {
      ans = {string(1, s[idx])};
    }
    ++idx;
    return ans;
  }

  set<string> term() {
    set<string> ans{""};
    while (idx < s.size() && (s[idx] == '{' || isalpha(s[idx]))) {
      auto sub = item();
      set<string> tmp;
      for (const auto &l : ans) {
        for (const auto &r : sub) {
          tmp.emplace(l + r);
        }
      }
      ans = move(tmp);
    }
    return ans;
  }
  set<string> expr() {
    set<string> ans;
    while (idx < s.size()) {
      ans.merge(term());
      if (idx < s.size() && s[idx] == ',') {
        ++idx;
        continue;
      } else {
        break;
      }
    }
    return ans;
  }

public:
  vector<string> braceExpansionII(string expression) {
    s = expression;
    idx = 0;
    auto ans = expr();
    return {begin(ans), end(ans)};
  }
};
