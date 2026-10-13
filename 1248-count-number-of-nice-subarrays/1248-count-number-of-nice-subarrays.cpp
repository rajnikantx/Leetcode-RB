class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        int n= nums.size();
        unordered_map<int, int> mp;
        int odd_count= 0;

        int ans= 0;
        mp[0]= 1;

        for(int i=0;i<n;++i) {
            if(nums[i]%2 != 0) odd_count++;
            int needed= odd_count- k;

            // if(mp.find(needed) != mp.end()) {
            //     ans += mp[needed];
            // }
            ans+= mp[needed];

            mp[odd_count]++;
        }

        return ans;
    }
};