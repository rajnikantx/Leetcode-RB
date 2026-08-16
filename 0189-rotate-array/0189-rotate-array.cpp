/*
APPROACHES:-
a. reverse
b. cycle replacing
*/

/*
What you were trying: Update nums[idx] first (write to current position), then move idx forward to idx+k. This is a "stand here, write here, then walk forward" model.

What's actually correct: Compute next = idx+k first, rescue whatever value is sitting at next into temp, then write your carried value into next, and only then update idx = next. This is a "look ahead, rescue what's there, write, then catch up" model.
Why it matters: If you write to idx immediately (your version), you're writing to a position you've already "arrived at" — but the value that truly needs saving is the one at your destination (idx+k), which you haven't read yet. Writing to next first (and saving its old value into temp before overwriting) is what prevents data loss — you always rescue before you overwrite.
*/

// class Solution {
// public:
//     void rotate(vector<int>& nums, int k) {
//         k%=nums.size();
//         reverse(nums.begin(), nums.end());
//         reverse(nums.begin(), nums.begin()+k);
//         reverse(nums.begin()+k, nums.end());
//     }
// };


// class Solution {
// public:
//     void rotate(vector<int>& nums, int k) {
//         int n= nums.size();
//         k %= n;
//         if(k==0) return;

//         int start= 0;
//         int count= 0;

//         while(count<n) {
//             int idx= start;
//             int temp= nums[start];

//             do{
//                 int next= (idx+k) % n;
//                 int nextTemp= nums[next];
//                 nums[next]= temp;
//                 temp= nextTemp;
//                 idx= next;
//                 count++;
//             } while(idx!= start);

//             start++;
//         }
//     }
// };



class Solution {
public:
    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k %= n;
        if (k == 0) return;

        int count = 0;
        int start = 0;

        while (count < n) {
            int idx = start;
            int temp = nums[start];   // save original value before it's overwritten

            do {
                int prev = (idx - k + n) % n;
                nums[idx] = (prev == start) ? temp : nums[prev];
                idx = prev;
                count++;
            } while (idx != start);

            start++;
        }
    }
};