class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        int totaledge = edges.size();
        vector<vector<int>> graph(n);
        for(int i = 0; i < totaledge; ++i) {
            int a = edges[i][0];
            int b = edges[i][1];
            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        vector<bool> visited(n);
        int connectedComponent = 0;

        for(int i = 0; i < n; ++i) {
            if(visited[i]) continue;

            queue<int> q;
            q.push(i);
            visited[i] = true;

            int edgeCount = 0;
            int vertexCount = 0;
            
            while(!q.empty()) {
                int node = q.front();
                q.pop();

                vertexCount++;
                for(int neighbor: graph[node]) {
                    edgeCount++;
                    if(!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                    }
                }
            } 

            if(edgeCount == vertexCount * (vertexCount - 1)) {
                connectedComponent++;
            }
        }

        return connectedComponent;
    }
};
