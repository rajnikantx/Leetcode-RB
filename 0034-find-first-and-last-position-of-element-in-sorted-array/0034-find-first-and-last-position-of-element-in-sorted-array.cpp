class Solution {
  public:
    vector<int> searchRange(vector<int>& arr, int target) {
        int first=findFirst(arr, target);
        int last=findLast(arr, target);

        return {first, last};

    }

  private:
    int findFirst(const vector<int>& arr, int target) {
        int lo = 0, hi = arr.size() - 1;
        int result = -1;
        
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] == target) {
                result = mid; 
                hi=mid-1;
            } else if (arr[mid] > target) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return result;
    }

    int findLast(const vector<int>& arr, int target) {
        int lo = 0, hi = arr.size() - 1;
        int result = -1;
        
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] == target) {
                result = mid;
                lo = mid + 1;
            } else if (arr[mid] > target) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return result;
    }
};

/*
APPROACHES:-
a. binary search: T= O(log(n)), S= O(1)
*/

/*
METHODS:-
a. Core Idea: You check for an exact match immediately, save the index, and aggressively shrink the window to find earlier duplicates.
b. You don't look for exact matches inside the loop. Instead, you use boundaries to squeeze the pointers together until they trap the first possible location, getting the result at the end.
*/