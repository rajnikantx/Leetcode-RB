class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        int n= nums.size();
        unordered_map<int,int> mp;
        unordered_set<int> unique;
        vector<int> ans;

        for(int i=0;i<nums.size();++i) {
            mp[nums[i]]++;

            if(mp[nums[i]]> n/3 && !unique.count(nums[i])) {
                ans.push_back(nums[i]);
                unique.insert(nums[i]);
            }
        }

        return ans;
    }
};