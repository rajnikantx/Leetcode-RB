class Solution {
public:
    int minReorder(int n, vector<vector<int>>& connections) {
        // Fix 1: Map must map an int to a vector of pairs {neighbor, direction}
        unordered_map<int, vector<pair<int, int>>> mp;
        
        // Fix 2: visited array needs size 'n' (the total number of nodes)
        vector<bool> visited(n, false);

        // Fix 3: Loop through all connections to build the graph
        int num_edges = connections.size(); 
        for(int i = 0; i < num_edges; ++i) {
            int from = connections[i][0];
            int to = connections[i][1];

            // 1 means the original road goes from -> to (points AWAY from root, needs reorder)
            mp[from].push_back({to, 1});
            // 0 means the original road goes to -> from (points TOWARD root, no change needed)
            mp[to].push_back({from, 0});
        }

        int change_count = 0;
        
        // Start DFS from node 0
        dfs(0, mp, visited, change_count);
        
        return change_count;
    }

    // Fix 4: Completed the DFS function logic using your map structure
    void dfs(int node, unordered_map<int, vector<pair<int, int>>>& mp, vector<bool>& visited, int& change_count) {
        visited[node] = true;
        
        // Safely check if the node has any registered neighbors
        auto it = mp.find(node);
        if (it == mp.end()) return;
        
        // Traverse all neighbors of the current node
        for (const auto& [neighbor, direction] : it->second) {
            if (!visited[neighbor]) {
                // If direction is 1, the arrow points away from 0. We must reverse it.
                if (direction == 1) {
                    change_count++;
                }
                // Recurse into the neighbor
                dfs(neighbor, mp, visited, change_count);
            }
        }
    }
};


// instead of using map, can we use vector to store?