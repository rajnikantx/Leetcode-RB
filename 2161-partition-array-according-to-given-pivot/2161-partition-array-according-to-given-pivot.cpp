/*
METHOD: One single loop without doing a first pass to count.
LOGIC DOCUMENTATION - pivotArray (LeetCode: Pivot Array)
==========================================================
2 PASS:-

THOUGHT 0: first find out length of each region then update in new array in same order
REASON: it will work out. but, 2 pass
VERDICT: Correct

1 PASS:-

THOUGHT 1: Using pointers from opposite ends.
REASON: Swapping elements from opposite ends will destroy relativity (relative order).
VERDICT: Correct to reject. Swapping across the array moves elements without
regard to what lies between them, so relative order within the "less than" and
"greater than" groups gets scrambled. Since the problem requires preserving
relative order, opposite-end swapping is the wrong approach.

----------------------------------------------------------

THOUGHT 2: Using pointers from the same end.
REASON: Track the last index for "less than" and "equal" elements, then
iterate the array to update this.
VERDICT: Partially right idea, but not the full mechanism. Tracking a single
same-end pointer and shifting elements degrades toward O(n^2) if done via
repeated shifting. It is a partial ancestor of the real one-pass idea (Thought 4),
not the complete solution itself.

----------------------------------------------------------

THOUGHT 3: Thinking of this problem as region-wise (3 regions).
REASON: It just makes sense for a pointers problem.
VERDICT: Correct - this is the key conceptual insight. The output array always
has the structure: [all < pivot] + [all == pivot] + [all > pivot], each region
internally preserving original relative order. This region-based framing is
also what enables the one-pass (no counting pre-pass) optimization: since the
array is always laid out in this fixed 3-region order, you can fill it from
both outer edges inward without knowing exact boundary sizes in advance.

----------------------------------------------------------

THOUGHT 4: One pointer for iteration, and two other pointers for tracking the
last element for "less than" and last element for "greater than".
REASON: Maintain relativity by handling one element at a time.
VERDICT: close but not correct

CORRECT: 2 pointer for iteration, and other 2 variable for tracking laste elemnt of "less than " and last element for "greater than".
TRICK: already initialzed all element with pivot.

THIS STILL SOLVES WITH O(N) SPACE COMPLEXITY.
I WAS THINKING OF O(1) SPACE COMPLEXITY. NOT POSSIBLE 
*/


// class Solution {
// public:
//     vector<int> pivotArray(vector<int>& nums, int pivot) {
//         int n = nums.size();
//         vector<int> ans(n, pivot);

//         int less_than = 0;
//         int greater_than = n-1;

//         int i = 0;
//         int j = n-1;

//         while(i < n && j >= 0) {
//             if(nums[i] < pivot) {
//                 ans[less_than] = nums[i];
//                 less_than++;
//             }
//             if(nums[j] > pivot) {
//                 ans[greater_than] = nums[j];
//                 greater_than--;
//             }

//             i++;
//             j--;
//         }

//         return ans;
//     }
// };



class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        int n = nums.size();
        vector<int> ans(n, pivot);

        int left = 0; 
        int right = n - 1; 

        for (int i = 0; i < n; i++) {
            int j = n - 1 - i; 

            if (nums[i] < pivot) {
                ans[left++] = nums[i];
            }
            if (nums[j] > pivot) {
                ans[right--] = nums[j];
            }
        }

        return ans;
    }
};