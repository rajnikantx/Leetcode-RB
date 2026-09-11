// class Solution {
// public:
//     int findShortestCycle(int n, vector<vector<int>>& edges) {
//         vector<vector<int>> graph(n);
//         for(int i=0;i<edges.size();++i) {
//             int from= edges[i][0];
//             int to= edges[i][1];

//             graph[from].push_back(to);
//             graph[to].push_back(from);
//         }

//         int ans= 1e9;

//         for(int i=0;i<n;++i) {
//             queue<int> q;
//             vector<int> dist(n, 0);
//             vector<int> parent(n, -1);
//             vector<bool> visited(n, false);

//             q.push(i);
//             visited[i]= true;

//             while(!q.empty()) {
//                 int node= q.front();
//                 q.pop();

//                 for(int neighbor: graph[node]) {
//                     if(!visited[neighbor]) {
//                         visited[neighbor]= true;
//                         q.push(neighbor);
//                         dist[neighbor]= dist[node]+1;
//                         parent[neighbor]= node;
//                     } else if(parent[node] != neighbor) {
//                         int cycleLength= dist[node] + dist[neighbor] + 1;
//                         ans= min(ans, cycleLength);
//                     }
//                 }
//             }
//         }

//         return ans==1e9 ? -1 : ans;
//     }
// };




class Solution {
public:
    int findShortestCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> graph(n);
        // vector<int> degree(n, 0);

        for (const auto& edge : edges) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
            // degree[edge[0]]++;
            // degree[edge[1]]++;
        }

        int ans = 1e9;

        // Reuse state vectors across iterations to avoid re-allocation overhead
        vector<int> dist(n, -1);
        vector<int> parent(n, -1);

        for (int i = 0; i < n; ++i) {
            // OPTIMIZATION 1: Skip leaf nodes / isolated nodes
            // if (degree[i] <= 1) continue;

            // OPTIMIZATION 2: Triangle found, no smaller cycle exists
            // if (ans == 3) break;

            // Reset tracking arrays
            fill(dist.begin(), dist.end(), -1);
            fill(parent.begin(), parent.end(), -1);

            queue<int> q;
            q.push(i);
            dist[i] = 0;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                // OPTIMIZATION 3: Depth Pruning
                // Any cycle found from this depth onward will be >= ans
                // if (2 * dist[node] + 1 >= ans) break;

                for (int neighbor : graph[node]) {
                    if (dist[neighbor] == -1) {
                        dist[neighbor] = dist[node] + 1;
                        parent[neighbor] = node;
                        q.push(neighbor);
                    } 
                    else if (parent[node] != neighbor) {
                        int cycleLength = dist[node] + dist[neighbor] + 1;
                        ans = min(ans, cycleLength);
                    }
                }
            }
        }

        return ans == 1e9 ? -1 : ans;
    }
};