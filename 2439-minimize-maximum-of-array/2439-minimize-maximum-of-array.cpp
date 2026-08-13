/*
since the decreased at one index also cause increment at previous index, 
then the avg will be preserved
*/
class Solution {
public:
    int minimizeArrayValue(vector<int>& nums) {
        int n= nums.size();
        long long ans=0;
        long long sum=0;
        for(int i=0;i<n;++i)
        {
            sum+=nums[i];
            ans= max(ans, (sum+i)/(i+1));// Ceiling division logic: (sum + i) / (i + 1)

        }
        return ans;
    }
};
