#include <vector>

using namespace std;

class Solution {
    int MOD = 1e9 + 7;

public:
    int numMusicPlaylists(int n, int goal, int k) {
        // memo[idx][used] stores results for subproblems
        vector<vector<long long>> memo(goal + 1, vector<long long>(n + 1, -1));
        return dfs(0, 0, n, goal, k, memo);
    }

    int dfs(int idx, int used, int n, int goal, int k, vector<vector<long long>>& memo) {
        // Base case: playlist is fully formed
        if (idx == goal) {
            return used == n ? 1 : 0; // Valid only if all n unique songs were played
        }

        if (memo[idx][used] != -1) return memo[idx][used];

        long long totalWays = 0;

        // Choice 1: Play a NEW (unused) song
        // There are (n - used) choices available
        if (n - used > 0) {
            long long newSong = ((long long)(n - used) * dfs(idx + 1, used + 1, n, goal, k, memo)) % MOD;
            totalWays = (totalWays + newSong) % MOD;
        }

        // Choice 2: Replay an OLD song
        // Can only replay if we have played more than k unique songs
        // There are (used - k) choices available
        if (used > k) {
            long long oldSong = ((long long)(used - k) * dfs(idx + 1, used, n, goal, k, memo)) % MOD;
            totalWays = (totalWays + oldSong) % MOD;
        }

        return memo[idx][used] = totalWays;
    }
};