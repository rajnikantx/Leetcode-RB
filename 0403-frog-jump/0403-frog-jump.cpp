// class Solution {
// public:
//     bool canCross(vector<int>& stones) {
//         int n = stones.size();
        
//         // Edge Case 1: 1 stone means already at destination
//         if (n == 1) return true;
//         // Edge Case 2: First jump must be 1 unit to stone position 1
//         if (stones[1] != 1) return false;

//         // dp[i][j] = can reach stone index 'i' using 'j' steps
//         vector<vector<bool>> dp(n, vector<bool>(n + 2, false));
//         dp[1][1] = true; // Base case: stone index 1 reached with 1 step

//         for (int idx = 2; idx < n; ++idx) {
//             for (int steps = 1; steps <= idx; ++steps) {
//                 int target_pos = stones[idx] - steps;

//                 // O(log N) Binary Search on vector (since 'stones' is sorted)
//                 auto it = lower_bound(stones.begin(), stones.begin() + idx, target_pos);

//                 // Check if target_pos exists in vector
//                 if (it != stones.begin() + idx && *it == target_pos) {
//                     int previous_idx = it - stones.begin();

//                     dp[idx][steps] = dp[previous_idx][steps]     || 
//                                      dp[previous_idx][steps - 1] || 
//                                      dp[previous_idx][steps + 1];
//                 }
//             }
//         }

//         // Check if final stone index (n - 1) is reachable
//         for (int steps = 1; steps <= n; ++steps) {
//             if (dp[n - 1][steps]) return true;
//         }

//         return false;
//     }
// };


#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    bool canCross(vector<int>& stones) {
        int n = stones.size();
        if (n == 1) return true;
        if (stones[1] != 1) return false;

        // dp[i] contains ONLY the jump sizes that successfully reached stone index i
        vector<vector<int>> dp(n);
        dp[1].push_back(1); // Base case: reached stone 1 with jump of 1

        for (int i = 1; i < n; ++i) {
            for (int k : dp[i]) {
                for (int step = k - 1; step <= k + 1; ++step) {
                    if (step > 0) {
                        int target_pos = stones[i] + step;

                        // Binary search only in the remaining portion of the array
                        auto it = lower_bound(stones.begin() + i + 1, stones.end(), target_pos);

                        if (it != stones.end() && *it == target_pos) {
                            int next_idx = it - stones.begin();

                            // Avoid storing duplicate step sizes for the same stone
                            if (dp[next_idx].empty() || dp[next_idx].back() != step) {
                                dp[next_idx].push_back(step);
                            }
                        }
                    }
                }
            }
        }

        // Final stone is reachable if its jump list is not empty
        return !dp[n - 1].empty();
    }
};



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



// class Solution {
// public:
//     bool canCross(vector<int>& stones) {
//         int n = stones.size();
//         if (n < 2 || stones[1] != 1) return false;

//         // Bridge: Map stone position -> stone index
//         unordered_map<int, int> pos_to_idx;
//         for (int i = 0; i < n; ++i) {
//             pos_to_idx[stones[i]] = i;
//         }

//         // dp[i] = set of jump sizes that can reach stone INDEX i
//         vector<unordered_set<int>> dp(n);
//         dp[1].insert(1); // Base case: reached stone index 1 with jump of 1 unit

//         for(int idx = 2; idx < n; ++idx) {
//             for(int steps = 1; steps <= idx; ++steps) {
//                 int target_pos = stones[idx] - steps; // Target is a position value

//                 // Check if a stone exists at target_pos
//                 if(pos_to_idx.count(target_pos)) {
//                     int prev_idx = pos_to_idx[target_pos]; // Get the INDEX of that target stone

//                     // Check if stone at prev_idx was reached via (steps-1), steps, or (steps+1)
//                     if(dp[prev_idx].count(steps) || 
//                        dp[prev_idx].count(steps - 1) || 
//                        dp[prev_idx].count(steps + 1)) {
                        
//                         dp[idx].insert(steps); // Record that stone INDEX idx is reachable
//                     } 
//                 }
//             }
//         }

//         // Check if the last stone INDEX (n - 1) was reached by any jump size
//         return !dp[n - 1].empty();
//     }
// };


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