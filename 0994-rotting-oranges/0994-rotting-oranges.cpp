class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m= grid.size();
        int n= grid[0].size();

        int fresh_oranges= 0;
        queue<pair<int, int>> q;
        for(int i=0;i<m;++i) {
            for(int j=0;j<n;++j) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    fresh_oranges++;
                }
            }
        }

        if (fresh_oranges == 0) return 0;

        int minutes= 0;
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        while(!q.empty() && fresh_oranges> 0) {
            int queue_size= q.size();
            
            for(int i=0;i<queue_size;++i) {
                auto [r, c]= q.front();
                q.pop();

                for(auto [dr, dc]: directions) {
                    int nr= r+dr;
                    int nc= c+dc;

                    if(nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == 1) {
                        grid[nr][nc]= 2;
                        q.push({nr, nc});
                        fresh_oranges--;
                    }
                }
            }

            if(!q.empty()) minutes++;
        }

        return fresh_oranges == 0 ? minutes : -1;
    }
};