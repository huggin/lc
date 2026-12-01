class Solution {
public:
  int nthUglyNumber(int n, int a, int b, int c) {
    int lo = 1, hi = 2e9;
    auto ok = [=](int v, long long a, long long b, long long c) {
      long long cnt = 0;
      cnt += v / a + v / b + v / c;
      cnt -= v / lcm(a, b) + v / lcm(b, c) + v / lcm(a, c);
      cnt += v / lcm(lcm(a, b), c);
      return cnt >= n;
    };

    int ans = -1;
    while (lo <= hi) {
      int mi = lo + (hi - lo) / 2;
      if (ok(mi, a, b, c)) {
        ans = mi;
        hi = mi - 1;
      } else {
        lo = mi + 1;
      }
    }
    return ans;
  }
};
