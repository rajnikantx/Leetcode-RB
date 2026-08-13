class Solution {
// TOP DOWN
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<int>> memo(n, vector<int>(amount + 1, -1));
        return dfs(amount, 0, coins, memo);
    }

    int dfs(int amount, int idx, vector<int>& coins, vector<vector<int>>& memo) {
        if (amount == 0) return 1;
        if (amount < 0 || idx >= coins.size()) return 0;

        if (memo[idx][amount] != -1) return memo[idx][amount];

        int take = dfs(amount - coins[idx], idx, coins, memo);
        int skip = dfs(amount, idx + 1, coins, memo);

        return memo[idx][amount] = take + skip;
    }
};


// class Solution {
// // BOTTOM UP
// /*
// dp[i] -> no. of coins needed for that amount till index i

// int -> cause integer overflow, use unsigned int
// */
// public:
//     int change(int amount, vector<int>& coins) {
//         int n= coins.size();
//         vector<vector<unsigned int>> dp(n+1, vector<unsigned int> (amount+1, 0));

//         for(int i=0;i<=n;++i) { // i wrote < instead of <=
//             dp[i][0]= 1;
//         }

//         for(int i=1;i<=n;++i) {
//             for(int j=1;j<=amount;++j) {
//                 if(coins[i-1]<=j) {
//                     dp[i][j]= dp[i][j-coins[i-1]] + dp[i-1][j];
//                 } else {
//                     dp[i][j]= dp[i-1][j];
//                 }
//             }
//         }

//         return dp[n][amount];
//     }
// };