// class Solution {
// // BOTTOM UP
// /*
// what i missed?
// at start i can jump to both 0th step and 1st step for free
// question is asking that i can start either from 0th step or 1st step

// what does dp[i] indicates? -> steps taken to react till index i
// why its working, without initialization of dp with any number?
// */
// public:
//     int minCostClimbingStairs(vector<int>& cost) {
//         int n=cost.size();
//         vector<int> dp(n+1);

//         dp[0]= 0;
//         // dp[1]= cost[0];
//         dp[1]= 0;
//         for(int i=2;i<n+1;++i) {
//             dp[i]= min(cost[i-2]+dp[i-2], cost[i-1]+dp[i-1]);
//         }

//         return dp[n];
//     }
// };





// class Solution {
// // OPTIMIZED BOTTOM UP
// /* 
// what does current indicates? -> steps taken to react till index i
// */
// public:
//     int minCostClimbingStairs(vector<int>& cost) {
//         int n= cost.size();

//         int prev2= 0;
//         int prev1= 0;
//         int current =0;
//         for(int i=2;i<n+1;++i) {
//             current= min(cost[i-2]+prev2, cost[i-1]+prev1);
//             prev2=prev1;
//             prev1=current;
//         }

//         return current;
//     }
// };



class Solution {
    // TOP DOWN
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n= cost.size();
        vector<int> memo(n+1, -1);

        return min(dfs(cost, 0, memo), dfs(cost, 1, memo));
    }

    int dfs(vector<int>& cost, int idx, vector<int>& memo) {
        if(idx>=cost.size()) return 0;

        if(memo[idx]!= -1) return memo[idx];

        int step1= dfs(cost, idx+1, memo);
        int step2= dfs(cost, idx+2, memo);

        memo[idx]= cost[idx] + min(step1, step2);

        return memo[idx];
    }
};