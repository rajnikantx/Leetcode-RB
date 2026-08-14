/*
LOGIC DOCUMENTATION:-
arithmetic sequence is defined by same difference between i,j
therefore we have 3 variable: i, diff, j (i-> )
we can also optimize to any 2 from these 3.

1. dp[i][j] -> length of longest arithmetic subsequence, ending at index i with j difference.
T= O(10^6), S= O(10^6);
difference can also be negative

or, 

2. dp[i][j] -> i indicates new element of sequence, j indicates last element of sequence

new element of sequence for each last element 
or, last element for each new element

*/

/*
MISTAKES:-
⚠️ The Myth: The "Loop Match" RuleThe Myth: Your loops must always iterate through the exact dimensions used to define your dp table. If the table is dp[i][diff], you must write a loop for i and a loop for diff.
The Reality: We loop through i and j (two array elements) instead of diff.
Main Point: In this problem, index pairs determine the state variables. We loop through the elements (i and j) to discover the keys (diff), rather than looping through the keys directly.
*/

class Solution {
// ATTEMPT 1
public:
    int longestArithSeqLength(vector<int>& nums) {
        int n= nums.size();
        if(n<=2) return n;
        vector<vector<int>> dp(n, vector<int>(1001, 1)); // dp[i][diff], i-> subsequence ending at index i, j-> difference possible from the index before i
        int offset= 500;
        int maxLength=0;

        for(int i=0;i<n;++i) { // new element of subsequence
            for(int j=0;j<i;++j) { // last element of subsequence
                int diff= nums[i]-nums[j]+offset;

                dp[i][diff]= dp[j][diff]+1;

                maxLength= max(maxLength, dp[i][diff]);
            }
        }

        return maxLength;
    }
};