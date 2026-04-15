//逆推
vector<vector<int> > dp(n, vector<int> (n));
for (int i = 0; i < n; i++) {
    for (int j = 0; j <= i; j++) {
        if (i == 0) dp[i][j] = w[i][j];
        else if (j == 0) dp[i][j] = dp[i - 1][j] + w[i][j];
        else if (j == 1) dp[i][j] = dp[i - 1][j - 1] + w[i][j];
        else dp[i][j] = max (dp[i - 1][j - 1], dp[i - 1][j]) + w[i][j];
    }
}

//顺推
vector<vector<int> > dp(n, vector<int> (n, 0));
dp[0][0] = w[0][0];
for (int i = 0; i + 1 < n; i++) {
    for (int j = 0; j <= i; j++) {
        dp[i + 1][j] = max(dp[i + 1][j], dp[i][j] + w[i + 1][j]);
        dp[i + 1][j + 1] = max(dp[i + 1][j + 1], dp[i][j] + w[i + 1][j + 1]);
    }
}

//记忆化搜索
vector<vector<int> > dp(n, vector<int> (n, -1));
auto dfs = [&](auto &self, int i , int j) {
    auto &res = dp[i][j];
    if (res != -1) return res;
    if (i == 0) return res = w[i][j];
    if (j == 0) return res = self(self, i - 1, j) + w[i][j];
    if (j == 1) return res = self(self, i - 1, j - 1) + w[i][j];
    return res = max(self(self, i - 1, j - 1), self(self, i - 1, j)) + w[i][j];
};
int ans = 0;
for (int j = 0; j < n; j++) {
    ans = max(ans, dfs(dfs, n - 1, j));
}

//拓扑搜索
vector<vector<int> > in_degree(n, vector<int> (n, 0));
for (int i = 0;i + 1 < n; i++) {
    for (int j = 0; j <= i; j++) {
        in_degree[i + 1][j]++;
        in_degree[i + 1][j + 1]++;
    }
}
vector<vector<int> > dp(n, vector<int> (n, 0));
queue<pair<int, int> > q;
for (int i = 0; i < n; i++) {
    for (int j = 0;j <= i; j++) {
        if (in_degree[i][j] == 0) {
            q.emplace(i, j);
            dp[i][j] = w[i][j];
        }
    }
}
pair<int, int> dirs[2] = {{1, 0}, {1, 1}};
while (!q.empty()) {
    auto [i, j] = q.front();
    q.pop();
    for (auto [dx, dy] : dirs) {
        int x = i + dx, y = j + dy;
        if (x == n) continue;
        dp[x][y] = max(dp[x][y], dp[i][j] + w[x][y]);
        in_degree[x][y]--;
        if (in_degree[x][y] == 0) q.emplace(x, y);
    }
}
