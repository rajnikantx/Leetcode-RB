class Solution {
public:
    long long maximumTotalCost(vector<int>& nums) {
        int n = nums.size();
        // dp[i][0] -> element nums[i] is ADDED (+)
        // dp[i][1] -> element nums[i] is SUBTRACTED (-)
        vector<vector<long long>> dp(n, vector<long long>(2, 0));

        // Base case: first element must always be added (positive)
        dp[0][0] = nums[0];
        dp[0][1] = LLONG_MIN; // Cannot subtract the very first element

        for (int i = 1; i < n; ++i) {
            // To add nums[i] positively, we can either:
            // 1. Split and start a new subarray after dp[i-1][0]
            // 2. Split and start a new subarray after dp[i-1][1]
            dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]) + nums[i];

            // To subtract nums[i] negatively, we MUST extend from dp[i-1][0]
            dp[i][1] = dp[i - 1][0] - nums[i];
        }

        return max(dp[n - 1][0], dp[n - 1][1]);
    }
};