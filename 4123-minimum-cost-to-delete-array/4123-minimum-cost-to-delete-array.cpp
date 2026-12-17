class Solution {
public:
    long long minCost(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        long long cost = (long long)nums[0] + nums[n - 1];

        // Sort middle elements: indices [1, n - 2] (end iterator is exclusive)
        if (n > 2) {
            sort(nums.begin() + 1, nums.begin() + n - 1);
        }

        long long mid_cost = 0;
        // Stop early enough that i + 1 <= n - 2 (never touches nums[n - 1])
        for (int i = 1; i + 1 < n - 1; i += 2) {
            long long temp = (long long)nums[i] + nums[i + 1];
            if (temp < 0) {
                mid_cost += temp;
            } else {
                break; // Sorted order means all later pairs are also >= 0
            }
        }

        return cost + mid_cost;
    }
};