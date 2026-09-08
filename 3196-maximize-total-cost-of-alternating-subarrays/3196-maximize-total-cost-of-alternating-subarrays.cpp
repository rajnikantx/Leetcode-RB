// class Solution {
// public:
//     long long maximumTotalCost(vector<int>& nums) {
//         int n= nums.size();
//         vector<vector<long long>> memo(n, vector<long long> (2, LLONG_MIN));

//         return dfs(nums, 0, 0, memo);
//     }

//     long long dfs(vector<int>& nums, int curr_idx, int dist, vector<vector<long long>>& memo) {
//         if(curr_idx>=nums.size()) return 0;

//         int parity= dist % 2;
//         if(memo[curr_idx][parity] != LLONG_MIN) return memo[curr_idx][parity];

//         long long split= nums[curr_idx] + dfs(nums, curr_idx + 1, 1, memo);
//         long long extend= 0; 
//         if(dist % 2 == 1) {
//             extend = -nums[curr_idx] + dfs(nums, curr_idx + 1, dist + 1, memo);
//         } else {
//             extend = nums[curr_idx] + dfs(nums, curr_idx + 1, dist + 1, memo);
//         }

//         return memo[curr_idx][parity]= max(extend, split);
//     } 
// };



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



// class Solution {
//     // RUNTIME ERROR
// public:
//     long long maximumTotalCost(vector<int>& nums) {
//         int n = nums.size();
        
//         vector<vector<long long>> dp(n, vector<long long>(2, LLONG_MIN));

//         dp[0][0] = nums[0];

//         for (int i = 1; i < n; ++i) {
//             long long split = max(dp[i - 1][0], dp[i - 1][1]) + nums[i];

//             long long extend_to_minus = dp[i - 1][0] - nums[i];
//             long long extend_to_plus = dp[i - 1][1] + nums[i];

//             dp[i][0] = max(split, extend_to_plus);
//             dp[i][1] = extend_to_minus;
//         }

//         return max(dp[n - 1][0], dp[n - 1][1]);
//     }
// };



// class Solution {
//     // RUNTIME ERROR
// public:
//     long long maximumTotalCost(vector<int>& nums) {
//         int n = nums.size();
        
//         long long prev_add = nums[0];
//         long long prev_sub = LLONG_MIN;

//         for (int i = 1; i < n; ++i) {
//             long long split = max(prev_add, prev_sub) + nums[i];

//             long long extend_to_minus = prev_add - nums[i];
//             long long extend_to_plus = prev_sub + nums[i];

//             prev_add = max(split, extend_to_plus);
//             prev_sub = extend_to_minus;
//         }

//         return max(prev_add, prev_sub);
//     }
// };