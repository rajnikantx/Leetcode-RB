class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n= coins.size();
        if(amount == 0) return 1;

        vector<vector<int>> memo(amount+1, vector<int> (n, -1));

        return dfs(amount, 0, coins, memo);
    }

    int dfs(int amount_left, int idx, vector<int>& coins, vector<vector<int>>& memo) {
        if(idx>= coins.size() || amount_left<0) return 0;
        if(amount_left == 0) return 1;

        if(memo[amount_left][idx] != -1) return memo[amount_left][idx];
        return memo[amount_left][idx] = dfs(amount_left - coins[idx], idx, coins, memo) + dfs(amount_left, idx + 1, coins, memo); 

    }
};
