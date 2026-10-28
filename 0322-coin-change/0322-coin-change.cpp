class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        if(amount == 0) return 0;

        vector<int> memo(amount+1, -1);
        
        int ans= dfs(coins, amount, memo);
        return ans==1e9? -1 : ans;
    }

    int dfs(vector<int>& coins, int amount, vector<int>& memo) {
        if(amount == 0) return 0;
        if(amount < 0) return -1;

        if(memo[amount] != -1) return memo[amount];

        int best= 1e9;
        for(int coin: coins) {
            if(amount >= coin) best= min(best, 1+ dfs(coins, amount-coin, memo));
        } 
        return memo[amount]= best;
    }
};