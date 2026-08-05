class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n=cost.size();
        vector<int> dp(n+1);

        dp[0]= 0;
        // dp[1]= cost[0];
        dp[1]= 0;
        for(int i=2;i<n+1;++i) {
            dp[i]= min(cost[i-2]+dp[i-2], cost[i-1]+dp[i-1]);
        }

        return dp[n];
    }
};


// what i missed?
// at start i can jump to both 0th step and 1st step for free
// question is asking that i can start either from 0th step or 1st step