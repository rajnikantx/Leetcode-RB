/*
since the decreased at one index also cause increment at previous index, 
then the avg will be preserved
*/

/*
APPROACHES:-
a. binary search : A problem can be solved using Binary Search on the answer space if it satisfies the property of monotonicity
To see exactly where this problem satisfies the monotonicity criteria, we have to look closely at the rules of the operation you are allowed to make:Choose an index i (where 1 ≤ i < n).Decrease nums[i] by 1.Increase nums[i - 1] by 1.This operation means you can move values from the right side of the array to the left side, but you can never move values from left to right.

b. prefix sum
*/
class Solution {
public:
    int minimizeArrayValue(vector<int>& nums) {
        int n= nums.size();
        long long ans=0;
        long long sum=0;
        for(int i=0;i<n;++i) {
            sum+=nums[i];
            ans= max(ans, (sum+i)/(i+1));// Ceiling division logic: (sum + i) / (i + 1)

        }
        return ans;
    }
};
