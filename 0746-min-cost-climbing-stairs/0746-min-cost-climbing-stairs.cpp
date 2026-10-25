class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n= cost.size();
        vector<int> memo(n, -1);

        return min(dfs(cost, 0, memo), dfs(cost, 1, memo));
    }

    int  dfs(vector<int>& cost, int idx, vector<int>& memo) {
        if(idx >= cost.size()) return 0;

        if(memo[idx] != -1) return memo[idx];

        return memo[idx]= cost[idx] + min(dfs(cost, idx+1, memo), dfs(cost, idx+2, memo));
    }
};