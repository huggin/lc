class SegTree {
public:
  int n, k;
  vector<int> a;
  vector<vector<vector<int>>> tree;

  SegTree(const vector<int> &input, int mod) {
    n = input.size();
    k = mod;
    a.resize(n);
    for (int i = 0; i < n; i++) {
      a[i] = input[i] % k;
    }
    tree.resize(4 * n, vector<vector<int>>(2, vector<int>(k, 0)));
    construct(1, 0, n - 1);
  }

  void construct(int v, int tl, int tr) {
    if (tl == tr) {
      tree[v][0][a[tl]] = 1;
      tree[v][1][a[tl]] = 1;
      return;
    }
    int tm = (tl + tr) >> 1;
    construct(v * 2, tl, tm);
    construct(v * 2 + 1, tm + 1, tr);
    tree[v] = std::move(combine(tree[v * 2], tree[v * 2 + 1]));
  }

  vector<vector<int>> combine(const vector<vector<int>> &a,
                              const vector<vector<int>> &b) {
    if (a.size() == 0)
      return b;
    if (b.size() == 0)
      return a;
    vector<vector<int>> c(2, vector<int>(k, 0));
    for (int i = 0; i < k; i++) {
      c[0][i] = a[0][i];
    }

    for (int i = 0; i < k; i++) {
      for (int j = 0; j < k; j++) {
        c[0][(i * j) % k] += a[1][i] * b[0][j];
        if (a[1][i] == 1 && b[1][j] == 1) {
          c[1][(i * j) % k] = 1;
        }
      }
    }
    return c;
  }

  void update(int v, int tl, int tr, int pos, int val) {
    if (tl == tr) {
      for (int i = 0; i < k; i++) {
        tree[v][0][i] = 0;
        tree[v][1][i] = 0;
      }
      a[pos] = val % k;
      tree[v][0][a[pos]] = 1;
      tree[v][1][a[pos]] = 1;
      return;
    }
    int tm = (tl + tr) >> 1;
    if (pos <= tm) {
      update(v * 2, tl, tm, pos, val);
    } else {
      update(v * 2 + 1, tm + 1, tr, pos, val);
    }
    tree[v] = std::move(combine(tree[v * 2], tree[v * 2 + 1]));
  }

  vector<vector<int>> query(int v, int tl, int tr, int l, int r) {
    if (tr < l || r < tl) {
      return {};
    }
    if (tl == l && tr == r) {
      return tree[v];
    }
    int tm = (tl + tr) >> 1;
    auto left = query(v * 2, tl, tm, l, min(tm, r));
    auto right = query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r);
    return combine(left, right);
  }
};

class Solution {
public:
  vector<int> resultArray(vector<int> &nums, int k,
                          vector<vector<int>> &queries) {
    SegTree sgt(nums, k);
    int n = queries.size();
    vector<int> ans(n, 0);
    for (int i = 0; i < n; i++) {
      int pos = queries[i][0];
      int val = queries[i][1] % k;
      int start = queries[i][2];
      int j = queries[i][3];
      sgt.update(1, 0, nums.size() - 1, pos, val);
      vector<vector<int>> temp =
          sgt.query(1, 0, nums.size() - 1, start, nums.size() - 1);
      ans[i] = temp[0][j];
    }
    return ans;
  }
};
