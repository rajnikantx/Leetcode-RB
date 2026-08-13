class Solution {
// Attempt 2
public:
    int jump(vector<int>& nums) {
        int n= nums.size();
        int farthest= 0;
        int currfar=0;
        int jump=0;
        for(int i=0;i<n-1;++i) {
            farthest= max(farthest, i+nums[i]);

            if(i==currfar) {
                currfar= farthest;
                jump++;
            }
        }

        return jump;
    }
};


/*
LOGIC DOCUMENTATION:-
we gotta find min. no. of jumps, and most importantly we can take any steps ranging from 1 to that value at index, so its kind of fractional knapsack.
we can solve this greedily => max posssible jumps at each index
Dynamic programming => 
*/

// class Solution {
// // Attempt 1
// // why its wrong? => i update the jump count everytime i found a index can give more jump, but it should be counted only once within that jump range and only if found greater than current jump index
// public:
//     int jump(vector<int>& nums) {
//         int n= nums.size();
//         int jumpidx=0;
//         int jump=0;
//         for(int i=0;i<n;++i) {
//             if(i+nums[i]>jumpidx && i<=jumpidx && jumpidx<=n-1) {
//                 jumpidx= max(i+nums[i], jumpidx);
//                 jump++;
//             }
//         }

//         return jump;
//     }
// };