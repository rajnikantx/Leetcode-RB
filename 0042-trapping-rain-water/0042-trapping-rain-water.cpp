class Solution {
public:
    int trap(vector<int>& height) {
        int n=height.size();
        int lo=0;
        int hi=n-1;
        int ans=0;
        int leftmax=0;
        int rightmax=0;

        while(lo < hi){
            leftmax= max(height[lo], leftmax);
            rightmax= max(height[hi], rightmax);

            if(height[lo] < height[hi]) {
                ans+=min(leftmax, rightmax) - height[lo];
                lo++;
            } else {
                ans+=min(leftmax, rightmax) - height[hi];
                hi--;
            }
        }

        return ans;
    }
};