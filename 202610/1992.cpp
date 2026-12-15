class Solution {
public:
  vector<vector<int>> findFarmland(vector<vector<int>> &land) {
    vector<vector<int>> ans;
    int m = land.size();
    int n = land[0].size();
    vector<vector<int>> visited(m, vector<int>(n));
    queue<pair<int, int>> q;
    int dx[4] = {-1, 0, 0, 1};
    int dy[4] = {0, -1, 1, 0};
    for (int i = 0; i < m; ++i) {
      for (int j = 0; j < n; ++j) {
        if (!visited[i][j] && land[i][j]) {
          visited[i][j] = 1;
          int mi_x = m, mi_y = n, ma_x = 0, ma_y = 0;
          q.emplace(i, j);
          while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            mi_x = min(mi_x, x);
            ma_x = max(ma_x, x);
            mi_y = min(mi_y, y);
            ma_y = max(ma_y, y);
            for (int k = 0; k < 4; ++k) {
              int nx = x + dx[k];
              int ny = y + dy[k];
              if (0 <= nx && nx < m && 0 <= ny && ny < n && !visited[nx][ny] &&
                  land[nx][ny]) {
                q.emplace(nx, ny);
                visited[nx][ny] = 1;
              }
            }
          }
          ans.push_back({mi_x, mi_y, ma_x, ma_y});
        }
      }
    }
    return ans;
  }
};
