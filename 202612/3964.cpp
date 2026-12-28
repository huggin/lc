class Solution {
public:
  int minLights(vector<int> &lights) {
    int n = lights.size();
    vector<int> on(n + 1);
    for (int i = 0; i < n; ++i) {
      if (lights[i] != 0) {
        int j = max(0, i - lights[i]);
        ++on[j];
        j = min(n - 1, i + lights[i]);
        --on[j + 1];
      }
    }
    for (int i = 1; i < n; ++i) {
      on[i] += on[i - 1];
    }
    int ans = 0;
    for (int i = 0; i < n; ++i) {
      if (on[i] == 0) {
        ++ans;
        if (i + 1 < n && on[i + 1] == 0) {
          on[i + 1] = 1;
          if (i + 2 < n)
            on[i + 2] = 1;
        }
      }
    }
    return ans;
  }
};
