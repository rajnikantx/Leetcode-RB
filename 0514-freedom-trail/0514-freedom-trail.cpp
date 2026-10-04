#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int findRotateSteps(string ring, string key) {
        int m = ring.size();
        int n = key.size();
        vector<vector<int>> memo(m, vector<int>(n, -1));

        return dfs(ring, key, 0, 0, memo);
    }

    int dfs(string& ring, string& key, int ring_idx, int key_idx, vector<vector<int>>& memo) {
        if (key_idx == key.size()) return 0;
        if (memo[ring_idx][key_idx] != -1) return memo[ring_idx][key_idx];

        // Base case: current ring position already matches key character
        if (ring[ring_idx] == key[key_idx]) {
            return memo[ring_idx][key_idx] = 1 + dfs(ring, key, ring_idx, key_idx + 1, memo);
        }

        // Choice 1: Next occurrence clockwise
        int cw_idx = findClockwise(ring, key[key_idx], (ring_idx + 1) % ring.size());
        int cw_dist = stepsToMatch(ring.size(), ring_idx, cw_idx);
        int cw_total = cw_dist + 1 + dfs(ring, key, cw_idx, key_idx + 1, memo);

        // Choice 2: Next occurrence counterclockwise
        int ccw_idx = findCounterClockwise(ring, key[key_idx], (ring_idx - 1 + ring.size()) % ring.size());
        int ccw_dist = stepsToMatch(ring.size(), ring_idx, ccw_idx);
        int ccw_total = ccw_dist + 1 + dfs(ring, key, ccw_idx, key_idx + 1, memo);

        return memo[ring_idx][key_idx] = min(cw_total, ccw_total);
    }

    // Helper to find next target character clockwise (recursion + if-else instead of loops)
    int findClockwise(string& ring, char target, int curr_idx) {
        if (ring[curr_idx] == target) return curr_idx;
        return findClockwise(ring, target, (curr_idx + 1) % ring.size());
    }

    // Helper to find next target character counterclockwise (recursion + if-else instead of loops)
    int findCounterClockwise(string& ring, char target, int curr_idx) {
        if (ring[curr_idx] == target) return curr_idx;
        return findCounterClockwise(ring, target, (curr_idx - 1 + ring.size()) % ring.size());
    }

    int stepsToMatch(int ring_size, int ring_idx, int target_idx) {
        int cw = abs(ring_idx - target_idx);
        int ccw = ring_size - cw;
        return min(cw, ccw);
    }
};