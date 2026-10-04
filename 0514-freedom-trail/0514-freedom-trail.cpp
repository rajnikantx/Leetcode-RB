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

        if (ring[ring_idx] == key[key_idx]) {
            return memo[ring_idx][key_idx] = 1 + dfs(ring, key, ring_idx, key_idx + 1, memo);
        }

        int n = ring.size();

        int cw_idx = findClockwise(ring, key[key_idx], (ring_idx + 1) % n);
        int cw_steps = (cw_idx - ring_idx + n) % n; // Direct CW rotation distance
        int cw_total = cw_steps + 1 + dfs(ring, key, cw_idx, key_idx + 1, memo);

        int ccw_idx = findCounterClockwise(ring, key[key_idx], (ring_idx - 1 + n) % n);
        int ccw_steps = (ring_idx - ccw_idx + n) % n; // Direct CCW rotation distance
        int ccw_total = ccw_steps + 1 + dfs(ring, key, ccw_idx, key_idx + 1, memo);

        return memo[ring_idx][key_idx] = min(cw_total, ccw_total);
    }

    int findClockwise(string& ring, char target, int curr_idx) {
        if (ring[curr_idx] == target) return curr_idx;
        return findClockwise(ring, target, (curr_idx + 1) % ring.size());
    }

    int findCounterClockwise(string& ring, char target, int curr_idx) {
        if (ring[curr_idx] == target) return curr_idx;
        return findCounterClockwise(ring, target, (curr_idx - 1 + ring.size()) % ring.size());
    }
};