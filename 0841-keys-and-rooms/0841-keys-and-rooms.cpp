/*
LOGIC DOCUMENTATION:-
since there are n room and each room contains the keys of other rooms.
it is like where each room is the node and there is a edge to the the room no. whose keys is present in that room no.
its simple traversal.
at last, check if there is any unvisited room
*/

/*
APPROACHES:-
A. BFS
2. DFS
*/

/*
IMPLEMENTATION MISTAKES:-
a. used q.top() instead of q.front() -> q.top() is not available
b. iterate the node intead of neighbor of node via adjacency list
c. forgot to update neighbor in recursive call 
*/

class Solution {
// BFS
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n=rooms.size();
        queue<int> q;
        vector<bool> visited(n, false);
        q.push(0);
        visited[0]= true;
        while(!q.empty()) {
            int node= q.front();
            q.pop();

            for(int neighbor: rooms[node]) {
                if(!visited[neighbor]) {
                    q.push(neighbor);
                    visited[neighbor]= true;
                }
            }
        }

        for(bool v: visited) {
            if(!v) return false;
        }

        return true;
    }
};



// class Solution {
// // DFS
// public:
//     bool canVisitAllRooms(vector<vector<int>>& rooms) {
//         int n= rooms.size();
//         vector<bool> visited(n, false);
//         dfs(rooms, 0, visited);

//         for(bool v: visited) {
//             if(!v) return false;
//         }

//         return true;
//     }

//     void dfs(vector<vector<int>>& rooms,int startNode, vector<bool>& visited) {
//         visited[startNode]= true;
//         for(int neighbor:rooms[startNode]) {
//             if(!visited[neighbor]) {
//                 visited[neighbor]= true;
//                 dfs(rooms, neighbor, visited;
//             }
//         }
//     }
// };