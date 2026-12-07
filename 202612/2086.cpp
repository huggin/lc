class Solution {
public:
  int minimumBuckets(string hamsters) {
    int ans = 0;
    int n = hamsters.size();
    vector<int> food(n);
    for (int i = 0; i < n; ++i) {
      if (hamsters[i] == 'H') {
        if (i > 0 && food[i - 1] == 1) {
          continue;
        } else if (i + 1 < n && hamsters[i + 1] == '.') {
          food[i + 1] = 1;
        } else if (i > 0) {
          if (hamsters[i - 1] == '.' && food[i - 1] == 0) {
            food[i - 1] = 1;
          } else {
            return -1;
          }
        } else {
          return -1;
        }
      }
    }
    return accumulate(food.begin(), food.end(), 0);
  }
};
