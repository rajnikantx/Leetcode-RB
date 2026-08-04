class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        stack<int> s;
        int ans=0;
        int height=0;
        int n=heights.size();

        for(int i=0; i<=n; ++i) {
            int curHeight;
            if (i == n) {
                curHeight = 0;
            } else {
                curHeight = heights[i];
            }

            while(!s.empty() && heights[s.top()] > curHeight) {
                height = heights[s.top()];
                s.pop();

                int width = s.empty() ? i : (i - s.top() - 1);
                ans = max(height * width, ans);
            }
            s.push(i);
        }

        return ans;
    }
};