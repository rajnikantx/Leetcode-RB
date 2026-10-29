#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int startColor = image[sr][sc];
        
        if(startColor != color) {
            dfs(image, sr, sc, color, startColor);
        }

        return image;
    }

    void dfs(vector<vector<int>>& image, int sr, int sc, int color, int startColor) {
        if(sr < 0 || sr >= image.size()) return;
        if(sc < 0 || sc >= image[0].size()) return;

        if(image[sr][sc] == startColor) {
            image[sr][sc] = color;

            dfs(image, sr + 1, sc, color, startColor);
            dfs(image, sr - 1, sc, color, startColor);
            dfs(image, sr, sc + 1, color, startColor);
            dfs(image, sr, sc - 1, color, startColor);
        }
    }
};