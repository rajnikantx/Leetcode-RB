class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int lo= *min_element(bloomDay.begin(), bloomDay.end());
        int hi= *max_element(bloomDay.begin(), bloomDay.end());

        int ans= -1;
        while(lo <= hi) {
            int curr_day=lo+(hi-lo)/2;
            int curr_bouquet= 0;
            int adjacent_flower= 0;

            for(int i=0;i<bloomDay.size();++i) {
                if(bloomDay[i] <= curr_day) {
                    adjacent_flower+= 1;
                    if(adjacent_flower == k) {
                        adjacent_flower= 0;
                        curr_bouquet+=1;
                    } 
                } else {
                    adjacent_flower= 0;
                }
            }

            if(curr_bouquet >= m) {
                hi= curr_day-1;
                ans= curr_day;
            } else {
                lo= curr_day+1;
            }
        }

        return ans;
    }

};