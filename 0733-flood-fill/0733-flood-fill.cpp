class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int startColor = image[sr][sc];
        if(startColor == color) return image;

        int rows= image.size();
        int cols= image[0].size();

        vector<pair<int, int>> steps= {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        queue<pair<int, int>> q;
        q.push({sr, sc});
        image[sr][sc]= color;

        while(!q.empty()) {
            auto [r, c]= q.front();
            q.pop();
            
            for(auto [dr, dc]: steps) {
                int nr= r+ dr;
                int nc= c+ dc;

                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && image[nr][nc] == startColor) {
                    image[nr][nc] = color;
                    q.push({nr, nc});
                }
            }
        }

        return image;
    }
};