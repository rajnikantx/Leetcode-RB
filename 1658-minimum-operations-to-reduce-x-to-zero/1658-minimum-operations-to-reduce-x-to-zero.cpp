class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n= nums.size();
        int total_sum = 0;
        for (int num : nums) {
            total_sum += num;
        }

        int target = total_sum - x;

        // if (target < 0) return -1;
        // if (target == 0) return n;
        
        int left= 0;
        int currSum= 0;
        int ans= -1;

        for(int right=0;right<n;++right) {
            currSum+= nums[right];

            while(currSum>target && left<=right) {
                currSum-= nums[left];
                left++;
            }

            if(currSum == target) ans= max(ans, right-left+1);
        }

        if(ans!= -1) return n-ans;
        else return -1;
    }
};
