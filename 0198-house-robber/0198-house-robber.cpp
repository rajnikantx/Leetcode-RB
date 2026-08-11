class Solution {
// TOP DOWN
public:
    int rob(vector<int>& nums) {
        int n=nums.size();
        vector<int> memo(n, -1);
        return dfs(nums, 0, memo);
    }

    int dfs(vector<int>& nums, int idx, vector<int>& memo) {
        if(idx>=nums.size()) return 0;
        if(memo[idx] != -1) return memo[idx];

        int rob= nums[idx]+ dfs(nums, idx+2, memo);
        int skip= dfs(nums, idx+1, memo);

        memo[idx]= max(rob, skip);

        return memo[idx];
    }
};



// class Solution {
// // OPTIMIZED BOTTOM UP
// public:
//     int rob(vector<int>& nums) {
//         int n=nums.size();
//         if(n==1) return nums[0];
//         if(n==2) return max(nums[0], nums[1]);
//         int prev1= nums[0];
//         int prev2= max(nums[0], nums[1]);
//         int current=0;
//         for(int i=2;i<n;++i) {
//             current= max(nums[i]+prev1, prev2);
//             prev1=prev2;
//             prev2=current;
//         }

//         return current;
//     }
// };

// class Solution {
// // OPTIMIZED BOTTOM UP
// /*
// how does it handle the prev1 and prev2 without basecase?
// can it be done same with vector (without optimization)?
// */
// public:
//     int rob(vector<int>& nums) {
//         int prev1 = 0, prev2 = 0;
//         for (int num : nums) {
//             int current = max(prev1, prev2 + num);
//             prev2 = prev1;
//             prev1 = current;
//         }
//         return prev1;
//     }
// };

// class Solution {
// // BOTTOM UP
// /*
// MISTAKES:-
// a. i missed edge-case handling for small input sizes.
// */
// public:
//     int rob(vector<int>& nums) {
//         int n= nums.size();
//         vector<int> dp(n, 0);

//         if(n==1) return nums[0];
//         if(n==2) return max(nums[0], nums[1]);

//         dp[0]=nums[0];
//         dp[1]=max(nums[0], nums[1]);// it was giving error, because i missed the small input size than this edgecase.
//         for(int i=1;i<n;++i) {
//             dp[i]= max(nums[i]+dp[i-2] , dp[i-1]);
//         }

//         return dp[n-1];
//     }
// };