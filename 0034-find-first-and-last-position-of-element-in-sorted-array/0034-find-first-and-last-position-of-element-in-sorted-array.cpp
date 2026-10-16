class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first= firstIndex(nums, target);
        int last= lastIndex(nums, target);

        return {first, last};
    }

private:
    int firstIndex(vector<int>& nums, int target) {
        int n= nums.size();
        int left= 0;
        int right= n-1;

        int ans= -1;
        while(left<= right) {
            int mid= left+(right- left)/2;

            if(nums[mid]< target) {
                left= mid+1;
            } else if(nums[mid]> target) {
                right= mid-1;
            } else {
                ans= mid;
                right= mid-1;
            }
        }

        return ans;
    }

    int lastIndex(vector<int>& nums, int target) {
        int n= nums.size();
        int left= 0;
        int right= n-1;

        int ans= -1;
        while(left<= right) {
            int mid= left+(right-left)/2;

            if(nums[mid]> target) {
                right= mid-1;
            } else if(nums[mid]< target) {
                left= mid+1;
            } else {
                ans= mid;
                left= mid+1;
            }
        }

        return ans;
    }
};