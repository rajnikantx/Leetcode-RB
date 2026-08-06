class Solution {
public:
    int minReorder(int n, vector<vector<int>>& connections) {
        unordered_map<int, vector<pair<int, int>>> mp;
        vector<bool> visited(n, false);
        int ans=0;

        for(int i=0;i<connections.size();++i) {
            int from= connections[i][0];
            int to= connections[i][1];

            mp[from].push_back({to, 1});
            mp[to].push_back({from, 0});
        }

        dfs(0, mp, visited, ans);

        return ans;
    }

    void dfs(int node, unordered_map<int, vector<pair<int, int>>>& mp, vector<bool>& visited, int& ans) {
        visited[node]= true;
        auto it= mp.find(node);
        if(it==mp.end()) return;

        for(const auto& [neighbour, weight]: it->second) {
            if(!visited[neighbour]) {
                ans+=weight;
                dfs(neighbour, mp, visited, ans);
            }

        }
    }
};

// instead of using map, can we use vector to store? YES