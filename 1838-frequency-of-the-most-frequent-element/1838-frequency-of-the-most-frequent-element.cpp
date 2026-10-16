class Solution {
public:
    int maxFrequency(vector<int>& nums, int k) {
        int n= nums.size();
        sort(nums.begin(), nums.end());

        int left= 0;
        long long curr_sum= 0;
        int ans= 0;
        for(int right=0;right<n;++right) {
            curr_sum+= nums[right];
            
            while((long long)(right-left+1)*nums[right] - curr_sum > k) {
                curr_sum-= nums[left];
                left++;
            }

            ans= max(ans, right-left+1);
        }

        return ans;
    }
};