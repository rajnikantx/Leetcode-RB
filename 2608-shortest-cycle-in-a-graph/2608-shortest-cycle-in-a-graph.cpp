class Solution {
public:
    int findShortestCycle(int n, vector<vector<int>>& edges) {
        vector<vector<int>> graph(n);
        for(int i=0;i<edges.size();++i) {
            int from= edges[i][0];
            int to= edges[i][1];

            graph[from].push_back(to);
            graph[to].push_back(from);
        }

        int ans= 1e9;

        for(int i=0;i<n;++i) {
            queue<int> q;
            vector<int> dist(n, 0);
            vector<int> parent(n, -1);
            vector<bool> visited(n, false);

            q.push(i);
            visited[i]= true;

            while(!q.empty()) {
                int node= q.front();
                q.pop();

                for(int neighbor: graph[node]) {
                    if(!visited[neighbor]) {
                        visited[neighbor]= true;
                        q.push(neighbor);
                        dist[neighbor]= dist[node]+1;
                        parent[neighbor]= node;
                    } else if(parent[node] != neighbor) {
                        int cycleLength= dist[node] + dist[neighbor] + 1;
                        ans= min(ans, cycleLength);
                    }
                }
            }
        }

        return ans==1e9 ? -1 : ans;
    }
};