class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        std::vector<std::vector<int>> memo(n);
        for (int i = 0; i < n; ++i) {
            memo[i] = std::vector<int>(i + 1, 1e9);
        }

        return dfs(triangle, 0, 0, memo);
    }


    int dfs(vector<vector<int>>& triangle, int i, int j, vector<vector<int>>& memo) {
        if(i>=triangle.size() || j>=triangle[i].size()) return 0;

        if(memo[i][j] != 1e9) return memo[i][j];

        int choice1= triangle[i][j] + dfs(triangle, i+1, j, memo);
        int choice2= triangle[i][j] + dfs(triangle, i+1, j+1, memo);

        return memo[i][j]= min(choice1, choice2);
    }
};