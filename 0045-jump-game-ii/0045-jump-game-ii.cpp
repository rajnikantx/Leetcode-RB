/*
LOGIC DOCUMENTATION:-
we gotta find min. no. of jumps, and most importantly we can take any steps ranging from 1 to that value at index, so its kind of fractional knapsack.
we can solve this greedily => max posssible jumps at each index
Dynamic programming => 
*/

// class Solution {
// // GREEDY => Attempt 1
// // why its wrong? => i update the jump count everytime i found a index can give more jump, but it should be counted only once within that jump range and only if found greater than current jump index
// public:
//     int jump(vector<int>& nums) {
//         int n= nums.size();
//         int jumpidx=0;
//         int jump=0;
//         for(int i=0;i<n;++i) {
//             if(i+nums[i]>jumpidx && i<=jumpidx && jumpidx<=n-1) {
//                 jumpidx= max(i+nums[i], jumpidx);
//                 jump++;
//             }
//         }

//         return jump;
//     }
// };


// class Solution {
// // GREEDY => Attempt 2
// public:
//     int jump(vector<int>& nums) {
//         int n= nums.size();
//         int farthest= 0;
//         int currfar=0;
//         int jump=0;
//         for(int i=0;i<n-1;++i) {
//             farthest= max(farthest, i+nums[i]);

//             if(i==currfar) {
//                 currfar= farthest;
//                 jump++;
//             }
//         }

//         return jump;
//     }
// };


class Solution {
// DP => Attempt 1
/*
dp[i]= no. of steps to reach index i
dp[i][j]= no. of steps to reach index j from steps till i

i think 1d dp wont work, because we also need to track the current jump that i had taken -> WRONG
1D will work fine.

we can consider only those steps, if it is smaller than current range and update all the i within that range
*/
public:
    int jump(vector<int>& nums) {
        int n = nums.size();
        // Initialize dp array with infinity (or a large number like 1e9)
        vector<int> dp(n, 1e9);
        
        // Base case: 0 jumps to reach index 0
        dp[0] = 0;

        for (int i = 0; i < n; ++i) {
            // From index i, jump to all reachable future indices
            for (int jump = 1; jump <= nums[i] && i + jump < n; ++jump) {
                dp[i + jump] = min(dp[i + jump], dp[i] + 1);
            }
        }

        return dp[n - 1];
    }
};