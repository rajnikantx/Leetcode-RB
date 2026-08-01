class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        int n= intervals.size();
        sort(intervals.begin(), intervals.end(), [](const std::vector<int>& a, const std::vector<int>& b) {
            return a[1]< b[1];
        });

        int idx=1;
        int lastendtime= intervals[0][1];
        int ans=0;
        while(idx < n) {
            if(intervals[idx][0] < lastendtime) {
                ans++;
            }
            else {
                lastendtime= intervals[idx][1];
            }

            idx++;
        }

        return ans;
    }
};