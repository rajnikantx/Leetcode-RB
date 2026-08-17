// class Solution {
// public:
//     int subarraySum(vector<int>& nums, int k) {
//         int n = nums.size();
//         if (n == 0) return 0;

//         vector<int> prefixSum(n, 0);
//         prefixSum[0] = nums[0];
        
//         // Maps a prefix sum value to a list of indices where it occurs
//         unordered_map<int, vector<int>> mp;
//         mp[prefixSum[0]].push_back(0); // Fixed: Push back the index '0'

//         // Loop 1: Your original loop to fill prefixSum and map
//         for(int i = 1; i < n; ++i) {
//             prefixSum[i] = prefixSum[i-1] + nums[i];
//             mp[prefixSum[i]].push_back(i);
//         }

//         int ans = 0;
        
//         // Loop 2: Scan through each ending position 'i'
//         for(int i = 0; i < n; ++i) {
//             // Edge Case: If the prefix sum itself equals k, it's a valid subarray starting at index 0
//             if (prefixSum[i] == k) {
//                 ans++;
//             }

//             // Fixed Target Logic: We want prefixSum[i] - prefixSum[j] == k
//             // This means we are looking for a previous prefixSum[j] == prefixSum[i] - k
//             int target = prefixSum[i] - k;

//             if (mp.count(target)) {
//                 // We only want indices 'j' that came BEFORE our current index 'i' (j < i)
//                 for (int j : mp[target]) {
//                     if (j < i) {
//                         ans++;
//                     } else {
//                         // Since indices are added in increasing order, 
//                         // if j >= i, all remaining indices in this vector will also be >= i
//                         break; 
//                     }
//                 }
//             }
//         }
        
//         return ans; // Fixed: Added missing return statement
//     }
// };


// class Solution {
// public:
//     int subarraySum(vector<int>& nums, int k) {
//         int n = nums.size();
//         vector<int> prefixSum(n, 0);
        
//         // Map to store: [prefix_sum_value -> frequency count]
//         unordered_map<int, int> mp;
        
//         // Loop 1: Build the complete prefix sum array and populate the frequency map
//         prefixSum[0] = nums[0];
//         mp[prefixSum[0]]++;
//         for (int i = 1; i < n; ++i) {
//             prefixSum[i] = prefixSum[i-1] + nums[i];
//             mp[prefixSum[i]]++;
//         }

//         int ans = 0;
        
//         // Loop 2: Scan to find targets
//         for (int i = 0; i < n; ++i) {
//             // Edge Case: Subarray starts from index 0
//             if (prefixSum[i] == k) {
//                 ans++;
//             }

//             // We are about to look for previous prefix sums. 
//             // Remove the current prefixSum[i] from the map temporarily 
//             // so we don't accidentally match with ourselves or future elements.
//             mp[prefixSum[i]]--; 

//             int target = prefixSum[i] - k;
//             if (mp.count(target)) {
//                 ans += mp[target];
//             }
//         }

//         return ans;
//     }
// };



class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        // Map to store: [prefix_sum_value -> frequency count]
        unordered_map<int, int> mp;
        
        // Base case: A prefix sum of 0 has appeared 1 time (before we pick any elements)
        // This beautifully handles subarrays that start at index 0 without needing an 'if' check!
        mp[0] = 1; 
        
        int currentSum = 0;
        int ans = 0;
        
        // Single Pass Loop
        for (int num : nums) {
            // 1. Maintain the running prefix sum
            currentSum += num;
            
            // 2. Check if the required complement exists in the map
            int target = currentSum - k;
            if (mp.count(target)) {
                ans += mp[target];
            }
            
            // 3. Add the current prefix sum to the map for future elements to use
            mp[currentSum]++;
        }
        
        return ans;
    }
};
