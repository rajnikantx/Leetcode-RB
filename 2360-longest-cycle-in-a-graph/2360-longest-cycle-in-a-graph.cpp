// class Solution {
// public:
//     int longestCycle(vector<int>& edges) {
//         int n= edges.size();
//         vector<bool> visited(n, false);
//         unordered_map<int, int> lastVisited;

//         int count= 0;
//         int ans= -1;
//         for(int i=0;i<edges.size();++i) {
//             if(visited[i]) continue;

//             lastVisited.clear(); 
//             count= 0;
//             int node= i;
//             // lastVisited[node]= count;

//             while(!visited[node] && node != -1) {
//                 visited[node]= true; // FIX 2
//                 lastVisited[node]= count; // FIX 3
//                 int neighbor= edges[node];
//                 if(neighbor == -1) break; // FIX 1

//                 count++;

//                 // if(visited[neighbor]) {
//                 //     ans= max(ans, count- lastVisited[neighbor]);
//                 //     break;
//                 // }

//                 if (lastVisited.count(neighbor)) {
//                     ans = max(ans, count - lastVisited[neighbor]);
//                     break;
//                 }
                
//                 node= neighbor;
//             }
//         }

//         return ans;
//     }
// };

class Solution {
public:
    int longestCycle(vector<int>& edges) {
        int n = edges.size();
        // Replacing unordered_map with a fast vector array
        vector<int> lastVisited(n, -1); 
        // Tracks which starting node found this path
        vector<int> fromNode(n, -1);    
        vector<bool> visited(n, false);
        int count = 0;
        int ans = -1;

        for (int i = 0; i < edges.size(); ++i) {
            if (visited[i]) continue;
            
            count = 0;
            int node = i;

            while (node != -1 && !visited[node]) {
                visited[node] = true;
                lastVisited[node] = count;
                fromNode[node] = i; // Mark that this node belongs to path starting at 'i'
                
                int neighbor = edges[node];
                if (neighbor == -1) break;
                
                count++;
                
                // Only a cycle if the neighbor belongs to the CURRENT path 'i'
                if (fromNode[neighbor] == i) {
                    ans = max(ans, count - lastVisited[neighbor]);
                    break;
                }
                
                node = neighbor;
            }
        }
        return ans;
    }
};
