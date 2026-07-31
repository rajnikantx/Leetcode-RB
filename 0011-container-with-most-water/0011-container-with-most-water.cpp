class Solution {
public:
    int maxArea(vector<int>& height) {
        int lo = 0;
        int hi = height.size() - 1;
        int area = 0;
        int ans = 0;
        
        while (lo < hi) {
            area = (hi - lo) * min(height[lo], height[hi]);
            ans = max(ans, area);
            
            if (height[lo] < height[hi]) {
                lo++;
            } else {
                hi--;
            }
        }
        return ans;
    }
};
