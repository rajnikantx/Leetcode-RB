class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n=rooms.size();
        vector<bool> visited(n, false);
        queue<int> q;

        q.push(0);
        visited[0]= true;
        int visitedCount=1;

        while(!q.empty()) {
            int currentRoom= q.front();
            q.pop();

            for(int key: rooms[currentRoom]) {
                if(!visited[key]) {
                    q.push(key);
                    visited[key]= true;
                    visitedCount++;
                }
            }
        }

        return visitedCount==n;
    }
};


// class Solution {
// public:
//     bool canVisitAllRooms(vector<vector<int>>& rooms) {
//         int n=rooms.size();
//         vector<bool> visited(n, false);

//         dfs(0, rooms, visited);

//         for(bool v: visited) {
//             if(!v) return false;
//         }

//         return true;
//     }

//     void dfs(int room, vector<vector<int>>& rooms, vector<bool>& visited) {
//         visited[room]= true;
//         for(int key: rooms[room]) {
//             if(!visited[key]){
//                 dfs(key, rooms, visited);
//             }
//         }
//     }
// };