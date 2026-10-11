class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        sort(nums.begin(), nums.end());

        for (int i = 0; i < n - 2; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;

            int first = nums[i];
            unordered_set<int> unique;

            int j = i + 1;

            while (j < n) {
                int third = nums[j];
                int second = -(first + third);

                if (unique.count(second)) {
                    ans.push_back({first, second, third});
                    
                    while (j + 1 < n && nums[j + 1] == nums[j]) {
                        ++j;
                    }
                }

                unique.insert(third);
                ++j;
            }
        }

        return ans;
    }
};