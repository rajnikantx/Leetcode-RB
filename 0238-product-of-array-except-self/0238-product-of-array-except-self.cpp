class Solution {
// OPTIMIZED PREFIX AND SUFFIX
// for optimizing this we need the prefix and suffix of a index at the same time
// can we do this using while loop and nums size n ? WRONG
// we need to get the total product once in a variable, then get the prefix and suffix by dividing -> if so then we better divide by the number itself ? WRONG

// we need the prefix ans suffix both to get the answer, but it is not necessary to get both simultaneourlsy, -> TRICK was here to to not get the simultaneously, and but get the one frist then get the other on that same vector
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n= nums.size();
        vector<int> ans(n, 1);
        // ans[0]= 1; // initialize all element to 1
        for(int i=1;i<n;++i) {
            ans[i]= nums[i-1] * ans[i-1];
        }

        // for(int i=n-2;i>=0;--i) {
        //     ans[i]= nums[i+1] * ans[i+1]; // multiply directly using ans[i+1] instead of a separate suffix variable, your code will overwrite and corrupt the data before you can use it.
        // }
        int suffix=1;
        for(int i=n-1;i>=0;--i) {
            ans[i]*=suffix;
            suffix*=nums[i];
        }

        return ans;
    }
};


/*
LOGIC DOCUMENTATION:-
product of all number except itself = product of its all left side element * product of its all right side element
but, such large product can lead to integer overflow?
*/

/*
APPROACHES:-
0. brute force : T= O(n^2), S= O(1)
a. 2 pointer : T= O(n^2), S= O(1)
b. prefix & suffix : T= O(n), S= O(2n)
c. optimized prefix & suffix : T= O(n), S= O(1)
d. division by self : T= O(n), S= o(1)
*/

// class Solution {
// // prefix & suffix
// public:
//     vector<int> productExceptSelf(vector<int>& nums) {
//         int n= nums.size();
//         vector<int> prefix(n);
//         prefix[0]= 1;
//         vector<int> suffix(n);
//         suffix[n-1]= 1;

//         for(int i=1;i< n;++i) {
//             prefix[i]= prefix[i-1]* nums[i-1];
//         }
//         // to store both prefix and suffix in the same direction, we have to use the nums size n in either , or we have to use while loop with one variable iterating backward.
        
//         for(int j=n-2;j>=0;--j) {
//             suffix[j] = suffix[j+1]* nums[j+1];
//         }

//         // since we have stored one  in forward and one backward, so have to use nums size n or while loop here.
//         // i am wrong for this we dont need this.
//         // we only need the prefix and suffix till i , so we need to get product at i

//         vector<int> ans(n);

//         for(int i=0;i<n;++i) {
//             ans[i]= prefix[i]* suffix[i];
//         }

//         return ans;
//     }
// };