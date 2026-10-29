#include <vector>
#include <queue>

using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        
        queue<pair<int, int>> q;
        int fresh_oranges = 0;
        
        // 1. Initialize queue with all rotten oranges and count fresh ones
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    fresh_oranges++;
                }
            }
        }
        
        // If there are no fresh oranges, 0 minutes are needed
        if (fresh_oranges == 0) return 0;
        
        int minutes = 0;
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        
        // 2. Process BFS level by level
        while (!q.empty() && fresh_oranges > 0) {
            int current_level_size = q.size();
            minutes++; // Increment time for the next wave of rotting
            
            for (int i = 0; i < current_level_size; ++i) {
                auto [r, c] = q.front();
                q.pop();
                
                for (auto [dr, dc] : directions) {
                    int nr = r + dr;
                    int nc = c + dc;
                    
                    // Only rot if the adjacent orange is FRESH (1)
                    if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2;
                        q.push({nr, nc});
                        fresh_oranges--;
                    }
                }
            }
        }
        
        // 3. If fresh oranges still remain, it's impossible to rot all
        return fresh_oranges == 0 ? minutes : -1;
    }
};
