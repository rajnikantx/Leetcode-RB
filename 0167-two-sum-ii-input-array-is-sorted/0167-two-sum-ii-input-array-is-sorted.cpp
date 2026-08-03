// class Solution {
// public:
//     vector<int> twoSum(vector<int>& numbers, int target) {
//         int n=numbers.size();
//         int lo=0;
//         int hi=n-1;

//         while(lo<hi) {
//             if(numbers[lo]+numbers[hi]<target) lo++;
//             else if(numbers[lo]+numbers[hi]>target) hi--;
//             else return {lo+1 , hi+1};
//         }

//         return {lo+1, hi+1};
//     }
// };

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int n= numbers.size();
        for(int i=0;i<n;++i) {
            int lo=i+1;
            int hi=n-1;
            int tofind= target-numbers[i];
            while(lo<=hi){
                int mid = lo + (hi - lo) / 2;
                if (numbers[mid] == tofind) {
                    return {i + 1, mid + 1}; 
                } else if (numbers[mid] < tofind) {
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
        }

        return {};
    }
};


// Approaches:
// 1. 2 pointers
// 2. binary search for each
// 3. hashmap(but failes for constant extra space)