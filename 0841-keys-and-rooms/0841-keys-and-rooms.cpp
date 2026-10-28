class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n= rooms.size();
        vector<bool> visited(n, false);
        visited[0]= true;

        dfs(rooms, 0, visited);
        for(int i=0;i<n;++i) {
            if(!visited[i]) return false;
        }

        return true;
    }

    void dfs(vector<vector<int>>& rooms,int startNode, vector<bool>& visited) {
        for(int neighbor: rooms[startNode]) {
            if(!visited[neighbor]) {
                visited[neighbor]= true;
                dfs(rooms, neighbor, visited);
            }
        }
    }
};