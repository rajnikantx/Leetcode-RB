// class Solution {
// // Dynamic Programming
// // dp[i][j]= can it reach index i with j previous steps
// public:
//     bool canCross(vector<int>& stones) {
//         int n = stones.size(); // FIX: Added missing variable definition
//         if (n > 1 && stones[1] != 1) return false; // FIX: added edge case handling

//         vector<vector<bool>> dp(n, vector<bool> (n+2, false)); // FIX: Changed type to bool
//         dp[1][1] = true;

//         for(int idx=2; idx<n; ++idx) { // FIX: Changed bounds to prevent out-of-bounds index n
//             for(int steps=1; steps<=n; ++steps) {
//                 if(stones[idx]-steps >= 0) {
//                     auto it = find(stones.begin(), stones.end(), stones[idx]-steps);
//                     if(it != stones.end()) {
//                         int previous_idx = distance(stones.begin(), it);
//                         dp[idx][steps] = dp[previous_idx][steps] || dp[previous_idx][steps-1] || dp[previous_idx][steps+1];
//                     }
//                 }
//             }
//         }

//         for(int steps=0; steps<=n+1; ++steps) { // FIX: Renamed 'i' to 'steps' to match body
//             if(dp[n-1][steps]) return true;
//         }

//         return false;
//     }
// };



// class Solution {
// // i focused on using index as key
// public:
//     bool canCross(vector<int>& stones) {
//         int n= stones.size();
//         unordered_map<int, unordered_set<int>> dp(n);
//         dp[1].push(1);

//         for(int idx=2;idx<n;++idx) {
//             for(int steps=1;steps<=n;++steps) {
//                 int target= stones[idx]-steps;
//                 if(target>=0) {
//                     if(dp[target].count(steps) || dp[target].count(steps-1]) || dp[target].count(steps+1)) {
//                         dp[target].push(steps)
//                     } 
//                 }
//             }
//         }

//         if(dp[n-1].count()) return true;

//         return false;
//     }
// };


#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

class Solution {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        if (n < 2 || stones[1] != 1) return false;

        // Bridge: Map stone position -> stone index
        unordered_map<int, int> pos_to_idx;
        for (int i = 0; i < n; ++i) {
            pos_to_idx[stones[i]] = i;
        }

        // dp[i] = set of jump sizes that can reach stone INDEX i
        vector<unordered_set<int>> dp(n);
        dp[1].insert(1); // Base case: reached stone index 1 with jump of 1 unit

        for(int idx = 2; idx < n; ++idx) {
            for(int steps = 1; steps <= idx; ++steps) {
                int target_pos = stones[idx] - steps; // Target is a position value

                // Check if a stone exists at target_pos
                if(pos_to_idx.count(target_pos)) {
                    int prev_idx = pos_to_idx[target_pos]; // Get the INDEX of that target stone

                    // Check if stone at prev_idx was reached via (steps-1), steps, or (steps+1)
                    if(dp[prev_idx].count(steps) || 
                       dp[prev_idx].count(steps - 1) || 
                       dp[prev_idx].count(steps + 1)) {
                        
                        dp[idx].insert(steps); // Record that stone INDEX idx is reachable
                    } 
                }
            }
        }

        // Check if the last stone INDEX (n - 1) was reached by any jump size
        return !dp[n - 1].empty();
    }
};


// class Solution {
// // it uses element itself as key
// public:
//     bool canCross(vector<int>& stones) {
//         int n = stones.size();
//         if (n < 2 || stones[1] != 1) return false;

//         // dp[stone_position] = set of jump sizes that reached this stone position
//         unordered_map<int, unordered_set<int>> dp;

//         // FIX 1: Base case at position 1 (stones[1] = 1) reached via a jump size of 1.
//         // FIX 2: std::unordered_set uses .insert(), not .push().
//         dp[1].insert(1);

//         for(int idx = 2; idx < n; ++idx) {
//             for(int steps = 1; steps <= idx; ++steps) {
//                 int target = stones[idx] - steps; // target is the previous stone position
                
//                 // Check if a stone actually exists at position 'target'
//                 if(dp.count(target)) {
//                     // FIX 3: Fixed bracket syntax typo 'steps-1]' and checked if previous stone at 'target'
//                     // was reached via jump size (steps-1), steps, or (steps+1).
//                     if(dp[target].count(steps) || dp[target].count(steps - 1) || dp[target].count(steps + 1)) {
//                         // FIX 4: Insert 'steps' into current stone's position 'stones[idx]' (not 'target').
//                         // FIX 5: Added missing semicolon.
//                         dp[stones[idx]].insert(steps);
//                     } 
//                 }
//             }
//         }

//         // FIX 6: Target position is 'stones[n-1]' (or 'stones.back()'), not index 'n-1'.
//         // FIX 7: '.count()' requires a key parameter; use '!dp[stones.back()].empty()' to check if reached.
//         if(dp.count(stones.back()) && !dp[stones.back()].empty()) return true;

//         return false;
//     }
// };