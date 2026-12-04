class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n= coins.size();
        vector<vector<unsigned long long>> dp(n, vector<unsigned long long>(amount+1, 0));

        for(int i=0;i<n;++i) {
            dp[i][0]= 1;
        }

        for(int i=0;i<n;++i) {
            for(int j=1;j<amount+1;++j) {
                unsigned long long exclude= 0;
                if(i> 0) {
                    exclude= dp[i-1][j];
                }

                unsigned long long include = 0;
                if (j - coins[i] >= 0) {
                    include = dp[i][j - coins[i]];
                }
                dp[i][j] = include + exclude;
            }
        }

        return dp[n-1][amount];
    }
};