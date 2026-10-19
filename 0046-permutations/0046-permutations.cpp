class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        int n= nums.size();
        vector<bool> used(nums.size(), false);
        vector<int> current;
        vector<vector<int>> ans;

        permuteHelper(nums, current, ans, used);

        return ans;
    }
    
    void permuteHelper(vector<int>& nums, vector<int>& current, vector<vector<int>>& ans, vector<bool>& used) {
        if(current.size() == nums.size()) {
            ans.push_back(current);
            return;
        }

        for(int i=0;i<nums.size();++i) {
            if (!used[i]) {
                used[i] = true;
                current.push_back(nums[i]);
                
                permuteHelper(nums, current, ans, used);
                
                current.pop_back();
                used[i] = false;
            }
        }
    }
};