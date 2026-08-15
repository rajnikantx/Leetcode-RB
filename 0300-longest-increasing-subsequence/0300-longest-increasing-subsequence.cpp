/*
LOGIC DOCUMENTATION:-
we need to find length of longest strictly subsequence, 
a. we can either continue the subsequence if it is greater 
or, 
start new subsequence

b. store the length of longest subsequence ending at index i and, extend by 1 if found any one greater than i or start the subsequence from current index i

c. how can binary search help here, i understand as monotonicity is present in question but how can it do in o nlogn , then for checking for whether that length is possible or not, it can start from anywhere and end at anywhere, this is where dp shines, now dont know how binary search can handle it. -> THIS IS NOT SIMILAR TO GENRAL BINARY SEARCH ON ANSWER ALGO

WHAT'S NEEDED -> PATIENCE SORTING OR, BINARY SEARCH ON DYNAMIC SUBSEQUENCE
we dont do binary search on nums but on tails vector that is always sorted at every step.
PATIENCE SORTING BECAUSE While your nums array is not sorted, the algorithm actively builds a mini-array (tails) that is perfectly sorted at every single step.
Every time you insert a number into tails, you insert it in a way that keeps tails increasing
Because tails stays perfectly sorted, your code can use Binary Search (lower_bound). If tails weren't sorted, binary search would completely break!
*/

/*
PATIENCE SORTING OR, BINARY SEARCH ON DYNAMIC SUBSEQUENCE

## 📝 Cheat Sheet: LIS via Binary Search (O(N log N)) 

* Do not track the actual subsequence. Track a Leaderboard of Best Endings (tails vector).
* Each index i in tails stores the smallest ending value found so far for an increasing subsequence of length i + 1.
* Because tails is always strictly sorted (monotonic), we can use Binary Search (std::lower_bound in C++) to find where each incoming number fits.

## The 2 Actions per Number
For every number x in the original array:

   1. APPEND (Extend the Record): If x is larger than the last element in tails, push it to the end. You just created a brand-new maximum length.
   2. OVERWRITE (Upgrade the Middle): If x is smaller than the last element, binary search finds the first element $\ge x$ and overwrites it. Do not delete anything after it! This updates a shorter subsequence to make it easier to grow in future steps.

*/
/*
APPROACHES:-
a. Dynamic Programming -> past result, choice & decions, optimal
b. Binary Search -> monotonicity
c. Segment Tree
d. Fenwick Tree
*/

// class Solution {
// // DP: T= 6.25*10^6, S= 2.5*10^3
// public:
//     int lengthOfLIS(vector<int>& nums) {
//         int n= nums.size();
//         vector<int> dp(n, 1); // intitalized with 1, as length of subsequence even with 1 number will 1.

//         int maxlength=1; 
//         for(int i=0;i<n;++i) {
//             for(int j=0;j<i;++j) {
//                 if(nums[i] > nums[j]) {
//                     dp[i]= max(dp[i], dp[j]+1);
//                 }
//             }
//             maxlength= max(maxlength, dp[i]);
//         }

//         return maxlength; // we need to return maxlengeth instead of dp[n-1, because we are storing the longest subsequence length ending at index i, it does not give guarantee that longest subsequence will end at last index n-1, it can be at any index before n-1 too
//     }
// };


class Solution {
// Binary Search
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> tails;

        for(int i = 0; i < n; ++i) {
            auto it = lower_bound(tails.begin(), tails.end(), nums[i]);
            if(it == tails.end()) { 
                tails.push_back(nums[i]);
            } else {
                *it = nums[i];
            }
        }

        return tails.size();
    }
};
