class Solution {
public:
    long long maximumTotalCost(vector<int>& nums) {
        int n= nums.size();
        vector<vector<long long>> memo(n, vector<long long> (2, LLONG_MIN));

        return dfs(nums, 0, 0, memo);
    }

    long long dfs(vector<int>& nums, int curr_idx, int dist, vector<vector<long long>>& memo) {
        if(curr_idx>=nums.size()) return 0;

        int parity= dist % 2;
        if(memo[curr_idx][parity] != LLONG_MIN) return memo[curr_idx][parity];

        long long split= nums[curr_idx] + dfs(nums, curr_idx + 1, 1, memo);
        long long extend= 0; 
        if(dist % 2 == 1) {
            extend = -nums[curr_idx] + dfs(nums, curr_idx + 1, dist + 1, memo);
        } else {
            extend = nums[curr_idx] + dfs(nums, curr_idx + 1, dist + 1, memo);
        }

        return memo[curr_idx][parity]= max(extend, split);
    } 
};