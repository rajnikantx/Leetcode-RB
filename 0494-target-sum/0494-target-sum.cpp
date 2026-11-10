class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int maxSum = 0;
        for(int i = 0; i < n; ++i) {
            maxSum += nums[i]; 
        }

        if (abs(target) > maxSum) return 0;

        vector<vector<int>> memo(n, vector<int>(2 * maxSum + 1, -1));

        return dfs(nums, 0, 0, target, maxSum, memo);
    }

    int dfs(vector<int>& nums, int idx, int currSum, int target, int maxSum, vector<vector<int>>& memo) {
        if (idx == nums.size()) {
            return currSum == target ? 1 : 0;
        }

        if (memo[idx][currSum + maxSum] != -1) {
            return memo[idx][currSum + maxSum];
        }

        int add = dfs(nums, idx + 1, currSum + nums[idx], target, maxSum, memo);
        int subtract = dfs(nums, idx + 1, currSum - nums[idx], target, maxSum, memo);

        return memo[idx][currSum + maxSum] = add + subtract;
    }
};