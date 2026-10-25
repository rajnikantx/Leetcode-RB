class Solution {
public:
    int rob(vector<int>& nums) {
        int n= nums.size();
        vector<int> memo(n, -1);

        return dfs(nums, 0, memo);
    }

    int dfs(vector<int>& nums, int idx, vector<int>& memo) {
        if(idx>= nums.size()) return 0;

        if(memo[idx] != -1) return memo[idx];

        return memo[idx] = max(nums[idx]+ dfs(nums, idx+2, memo), dfs(nums, idx+1, memo));
    }
};