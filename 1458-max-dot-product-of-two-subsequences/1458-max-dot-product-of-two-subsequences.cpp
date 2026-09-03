// class Solution {
// public:
//     int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
//         int m= nums1.size();
//         int n= nums2.size();
//         vector<vector<int>> memo(m, vector<int> (n, -1)); // initialize with -1e9

//         return dfs(nums1, nums2, 0, 0, memo);
//     }

//     int dfs(vector<int>& nums1, vector<int>& nums2, int i, int j, vector<vector<int>>& memo) {
//         if(i>=nums1.size() || j>nums2.size()) return 1; // return -1e8

//         if(memo[i][j] != -1e9) return memo[i][j];

//         int option1= nums[i]*nums[j] + dfs(nums1, nums2, i+1, j, memo); // don't add product here
//         int option2= nums[i]*nums[j] + dfs(nums1, nums2, i, j+1, memo); // don't add product here

//         // i missed 3rd option, int take= nums1[i]*nums2[j] + max(0, dfs(nums1, nums2, i+1, j+1, memo));
//         // i thought option1 and option2 will handle the int take case, but it will lead to wrong combinations, as Multiplying in option1 or option2 keeps one index fixed while advancing the other, which causes element reuse—a single number gets multiplied by multiple numbers, violating the rule that each element can be used at most once in a dot product.

//         memo[i][j]= max(option1, option2); // update with take
//         return memo[i][j];
//     }
// };


// class Solution {
// public:
//     int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
//         int m= nums1.size();
//         int n= nums2.size();
//         vector<vector<int>> memo(m, vector<int> (n, -1e9));

//         return dfs(nums1, nums2, 0, 0, memo);
//     }

//     int dfs(vector<int>& nums1, vector<int>& nums2, int i, int j, vector<vector<int>>& memo) {
//         if(i>=nums1.size() || j>=nums2.size()) return -1e8;

//         if(memo[i][j] != -1e9) return memo[i][j];

//         int take= nums1[i]*nums2[j] + max(0, dfs(nums1, nums2, i+1, j+1, memo));
//         int option1= dfs(nums1, nums2, i+1, j, memo);
//         int option2= dfs(nums1, nums2, i, j+1, memo);

//         memo[i][j]= max({take, option1, option2});
//         return memo[i][j];
//     }
// };



// class Solution {
// public:
//     int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
//         int m= nums1.size();
//         int n= nums2.size();
//         vector<vector<int>> dp(m, vector<int> (n, -1e9));

//         dp[0][0]= nums1[0]*nums2[0];

// // Base case 2: First row (i=0) - can only skip elements from nums2
//         for(int j=1;j<n;++j) {
//             dp[0][j]= max(dp[0][j-1], nums1[0]*nums2[j]);
//         }

//         // Base case 3: First column (j=0) - can only skip elements from nums1
//         for(int i=1;i<m;++i) {
//             dp[i][0]= max(dp[i-1][0], nums1[i]*nums2[0]);
//         }
//         for(int i=1;i<m;++i) {
//             for(int j=1;j<n;++j) {
//                 int skip_nums1= dp[i-1][j];
//                 int skip_nums2= dp[i][j-1];

//                 int take= nums1[i]*nums2[j] + max(0, dp[i-1][j-1]);

//                 dp[i][j]= max({skip_nums1, skip_nums2, take});
//             }
//         }

//         return dp[m-1][n-1];
//     }
// };




class Solution {
public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        int m= nums1.size();
        int n= nums2.size();
        vector<vector<int>> dp(m, vector<int>(n, -1e9));

        for(int i=0;i<m;++i) {
            for(int j=0;j<n;++j) {
                int curr= nums1[i]*nums2[j];

                // 1. Take current pair (+ previous best non-negative product if available)
                int take= curr;
                if(i>0 && j>0) take += max(0, dp[i-1][j-1]);

                // 2. Skip element in nums1
                int skip_nums1= (i>0)? dp[i-1][j] : -1e9;

                // 3. Skip element in nums2
                int skip_nums2= (j>0)? dp[i][j-1] : -1e9;

                dp[i][j]= max({take, skip_nums1, skip_nums2});
            }
        }

        return dp[m-1][n-1];
    }
};