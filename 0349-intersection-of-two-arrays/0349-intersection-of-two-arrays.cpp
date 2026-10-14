class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> unique;

        unordered_set<int> unique_ans;
        for(int i=0;i<nums1.size();++i) {
            unique.insert(nums1[i]);
        }

        for(int i=0;i<nums2.size();++i) {
            if(unique.count(nums2[i])) unique_ans.insert(nums2[i]);
        }

        vector<int> ans;

        for(auto& num: unique_ans) {
            ans.push_back(num);
        }

        return ans;
    }
};