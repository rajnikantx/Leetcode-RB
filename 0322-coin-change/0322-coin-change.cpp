class Solution {
// BOTTOM UP
/*
MISTAKES:-
i added 1 along with returning , but i should only add with take, as it is not added in skip, we can add to return if it is added to all the choices
*/
public:
    int coinChange(vector<int>& coins, int amount) {
        int n= coins.size();
        vector<vector<int>> memo(n+1, vector<int>(amount+1, -1));

        int ans= dfs(coins, amount, 0, memo);
        return ans >= 1e9 ? -1 : ans;
    }

    int dfs(vector<int>& coins, int amount, int idx, vector<vector<int>>& memo) {
        if(amount == 0) return 0;
        if(idx>=coins.size() || amount<0) return 1e9;

        if(memo[idx][amount] != -1) return memo[idx][amount];
        int take= 1 + dfs(coins, amount-coins[idx], idx, memo);
        int skip= dfs(coins, amount, idx+1, memo);

        memo[idx][amount]= min(take, skip);
        return memo[idx][amount];
    }
};



// class Solution {
// // OPTIMIZED BOTTOM UP

// /*
// what does dp[i] stores now -> minimum no. of coins required to store exact amount i
// */
// public:
//     int coinChange(vector<int>& coins, int amount) {
//         int n= coins.size();
//         vector<int> dp(amount+1, amount+1);

//         dp[0]=0;

//         for(int i=1;i<=n;++i) {
            
//         }
//     }
// };


// class Solution {
// // BOTTOM UP
// /*
// MISTAKES:-
// a. handling < and <=
// */
// public:
//     int coinChange(vector<int>& coins, int amount) {
//         int n= coins.size();
//         vector<vector<int>> dp(n+1, vector<int>(amount+1, amount+1));

//         for(int i=0;i<=n;++i) {
//             dp[i][0]=0;
//         }

//         for(int i=1;i<=n;++i) {
//             for(int j=1;j<=amount;++j) {
//                 if(coins[i-1] <= j) {
//                     dp[i][j]= min(dp[i][j-coins[i-1]] +1, dp[i-1][j]);
//                 } else {
//                     dp[i][j]= dp[i-1][j];
//                 }
//             }
//         }

//         return dp[n][amount] == amount+1 ? -1 : dp[n][amount];
//     }
// };