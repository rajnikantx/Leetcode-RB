class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n= rooms.size();
        vector<bool> visited(n, false);
        queue<int> q;

        q.push(0);
        visited[0]= true;

        while(!q.empty()) {
            int node= q.front();
            q.pop();

            for(int neighbor: rooms[node]) {
                if(visited[neighbor]) continue;
                visited[neighbor]= true;
                q.push(neighbor);
            }
        }

        for(int i=0;i<n;++i) {
            if(!visited[i]) return false;
        }

        return true;
    }
};