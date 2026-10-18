class Solution {
public:
    int maximumTastiness(vector<int>& price, int k) {
        int n= price.size();
        sort(price.begin(), price.end());

        int lo= 0;
        int hi= price[n-1]-price[0];
        int ans= 0;
        while(lo <= hi) {
            int mid= lo+(hi-lo)/2;

            int count= 1;
            int lastSeen= price[0];
            for(int i=1;i<n;++i) {
                if(price[i] - lastSeen >= mid) {
                    count++;
                    lastSeen= price[i];
                }
            }

            if(count >= k) {
                lo= mid+1;
                ans= mid;
            } else {
                hi= mid-1;
            }
        }

        return ans;
    }
};