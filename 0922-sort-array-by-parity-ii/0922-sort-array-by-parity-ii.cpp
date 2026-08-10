// class Solution {
// public:
//     vector<int> sortArrayByParityII(vector<int>& nums) {
//         int n= nums.size();
//         int evenidx=0;
//         int oddidx=1;

//         while(oddidx<n && evenidx<n) {
//             if(nums[oddidx]%2 !=0) oddidx+=2;
//             else if(nums[evenidx]%2 ==0) evenidx+=2;
//             else{
//                 swap(nums[evenidx], nums[oddidx]);
//                 oddidx+=2;
//                 evenidx+=2;
//             }
//         }

//         return nums;
//     }
// };

class Solution {
public:
    vector<int> sortArrayByParityII(vector<int>& nums) {
        int n= nums.size();
        int evenidx=0;
        int oddidx=1;

        while(oddidx<n && evenidx<n) {
            while(evenidx<n && nums[evenidx]%2 ==0) evenidx+=2;
            while(oddidx<n && nums[oddidx]%2 !=0) oddidx+=2;

            if(evenidx<n && oddidx<n) {
                swap(nums[evenidx], nums[oddidx]);
                evenidx+=2;
                oddidx+=2;
            }
        }

        return nums;
    }
};

/*
APPROACHES:-
a. brute force: 
b. 2 pointer: T= O(n), S= O(1)
*/

/*
ERROR:-
a. i didn't check whether oddidx and evenidx is less than n or not.
b. using 3 separate if gives error while else with if dont. -> With three separate if statements, all three run sequentially in every loop cycle. it tries to access the index without validation the outer while loop.
c. why else is working without condition. -> else works when both above dont works, means that thery both are at incorrect idx.
d. using while within while is better than if within while , due to fewer loops.
e. checking whether index is within bound or not is crucial.
*/