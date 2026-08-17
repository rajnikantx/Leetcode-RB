class Solution {
public:
    int profitableSchemes(int n, int minProfit, vector<int>& group, vector<int>& profit) {
        int m = group.size();
        int MOD = 1e9 + 7;
        
        // dp[i][j][k] = number of schemes from first 'i' crimes, using exactly 'j' members, generating at least 'k' profit
        vector<vector<vector<int>>> dp(m + 1, vector<vector<int>>(n + 1, vector<int>(minProfit + 1, 0))); 

        // Base case: 1 way to commit 0 crimes with 0 members and 0 profit
        dp[0][0][0] = 1;

        for(int i = 1; i <= m; ++i) {
            int curr_member = group[i - 1];
            int curr_profit = profit[i - 1];

            for(int j = 0; j <= n; ++j) {
                for(int k = 0; k <= minProfit; ++k) {
                    
                    // Skip the current crime
                    int skip = dp[i - 1][j][k];
                    
                    int take = 0;
                    if(j >= curr_member) {
                        int prev_profit = k - curr_profit;
                        // If the crime provides more profit than needed, we look back at the 0 profit state
                        if(prev_profit < 0) {
                            prev_profit = 0;
                        }
                        take = dp[i - 1][j - curr_member][prev_profit];
                    }

                    // Add both possibilities and apply modulo
                    dp[i][j][k] = (skip + take) % MOD;
                }
            }
        }

        // Sum up all schemes that achieve at least minProfit with ANY valid number of members (0 to n)
        int ans = 0;
        for(int j = 0; j <= n; ++j) {
            ans = (ans + dp[m][j][minProfit]) % MOD;
        }

        return ans;
    }
};