class Solution {
public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        int n = jobDifficulty.size();
        if (n < d) return -1;

        // Find the absolute maximum difficulty in the input to size our 3D memo
        int max_val = 0;
        for (int val : jobDifficulty) max_val = max(max_val, val);

        // 3D Memo table: [index][days_left][current_day_max]
        // Size: n x (d + 1) x (max_val + 1)
        vector<vector<vector<int>>> memo(
            n, vector<vector<int>>(d + 1, vector<int>(max_val + 1, -1))
        );

        return dfs(jobDifficulty, d, 0, 0, memo);
    }

    int dfs(vector<int>& jobDifficulty, int d, int idx, int current_day_max, vector<vector<vector<int>>>& memo) {
        int n = jobDifficulty.size();

        // Base Case 1: Out of jobs
        if (idx == n) {
            // If we also ran out of days exactly, this path is valid (cost is 0)
            // If we have days left but no jobs, this path is invalid (return infinity)
            return (d == 0) ? 0 : 1e9; 
        }
        
        // Base Case 2: Out of days but jobs are still left
        if (d == 0) return 1e9;

        // Return cached result if already calculated
        if (memo[idx][d][current_day_max] != -1) {
            return memo[idx][d][current_day_max];
        }

        // Update the maximum difficulty for the current day if we include this job
        int new_day_max = max(current_day_max, jobDifficulty[idx]);

        // Option 1: Keep extending the current day with the next job
        int keep_day = dfs(jobDifficulty, d, idx + 1, new_day_max, memo);

        // Option 2: Close the current day here. 
        // Cost incurred today is 'new_day_max'. Move to next day (d-1) and reset current_day_max to 0.
        int close_day = new_day_max + dfs(jobDifficulty, d - 1, idx + 1, 0, memo);

        // We want the minimum overall difficulty schedule
        return memo[idx][d][current_day_max] = min(keep_day, close_day);
    }
};
