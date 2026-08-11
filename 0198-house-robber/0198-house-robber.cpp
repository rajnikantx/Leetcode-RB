// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int n=nums.size();
//         vector<int> dp(n);

//         if(n==1) return nums[0];
//         if(n==2) return max(nums[0], nums[1]);

//         dp[0]= nums[0];
//         dp[1]= max(nums[0], nums[1]);

//         for(int i=2;i<n;++i) {
//             dp[i]= max(nums[i]+dp[i-2], dp[i-1]);
//         }

//         return dp[n-1];
//     }
// };


class Solution {
public:
    int rob(vector<int>& nums) {
        int n=nums.size();

        if(n==1) return nums[0];
        if(n==2) return max(nums[0], nums[1]);

        int a= nums[0];
        int b= max(nums[0], nums[1]);

        for(int i=2;i<n;++i) {
            int curr= max(nums[i]+a, b);
            a= b;
            b=curr;
        }

        return b;
    }
};