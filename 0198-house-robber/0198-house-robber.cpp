class Solution {
public:
    int rob(vector<int>& nums) {
        int n= nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];

        vector<int> dp(n, 0);

        dp[0]= nums[0];
        dp[1]= max(nums[0], nums[1]);
        for(int i=2;i<n;++i) {
            dp[i]= max(dp[i-1], nums[i]+dp[i-2]);
        }

        return dp[n-1];
    }
};

// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int n= nums.size();
//         vector<int> memo(n, -1);

//         return dfs(nums, 0, memo);
//     }

//     int dfs(vector<int>& nums, int idx, vector<int>& memo) {
//         if(idx>= nums.size()) return 0;

//         if(memo[idx] != -1) return memo[idx];

//         return memo[idx] = max(nums[idx]+ dfs(nums, idx+2, memo), dfs(nums, idx+1, memo));
//     }
// };