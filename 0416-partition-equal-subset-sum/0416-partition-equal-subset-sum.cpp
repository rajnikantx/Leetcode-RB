class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n= nums.size();
        int sum=0;
        for(int num:nums) {
            sum+=num;
        }

        int target=sum/2;
        if(sum%2!=0) return false;

        vector<vector<bool>> dp(n+1, vector<bool>(target+1, false));

        for(int i=0;i<nums.size();++i) {
            dp[i][0]= true;
        }
        for(int i=1;i<n+1;++i) {
            for(int j=0;j<target+1;++j) {
                if(j>=nums[i-1]) {
                    dp[i][j]= dp[i-1][j] || dp[i-1][j-nums[i-1]];
                } else {
                    dp[i][j]= dp[i-1][j];
                }
            }
        }

        return dp[n][target];
    }
};