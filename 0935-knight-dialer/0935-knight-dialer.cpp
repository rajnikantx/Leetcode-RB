class Solution {
    int MOD = 1e9 + 7;
    int memo[4][3][5001];

public:
    int knightDialer(int n) {
        memset(memo, -1, sizeof(memo));
        int ans = 0;

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 3; ++j) {
                ans = (ans + dfs(i, j, n)) % MOD;
            }
        }

        return ans;
    }

    int dfs(int i, int j, int n) {
        if (i < 0 || i > 3 || j < 0 || j > 2) return 0;
        if (i == 3 && j != 1) return 0; // Skip '*' at (3,0) and '#' at (3,2)
        if (n == 1) return 1;

        if (memo[i][j][n] != -1) return memo[i][j][n];

        long long count = 0;

        // All 8 knight moves
        count += dfs(i + 2, j + 1, n - 1);
        count += dfs(i + 2, j - 1, n - 1);
        count += dfs(i - 2, j + 1, n - 1);
        count += dfs(i - 2, j - 1, n - 1);
        count += dfs(i + 1, j + 2, n - 1);
        count += dfs(i + 1, j - 2, n - 1);
        count += dfs(i - 1, j + 2, n - 1);
        count += dfs(i - 1, j - 2, n - 1);

        return memo[i][j][n] = count % MOD;
    }
};