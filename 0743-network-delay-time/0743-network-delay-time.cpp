class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n+1);
        for(int i=0;i<times.size();++i) {
            int from= times[i][0];
            int to= times[i][1];
            int weight= times[i][2];

            graph[from].push_back({weight, to});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; 
        pq.push({0, k});
        vector<int> dist(n+1, 1e9);
        dist[k]= 0;

        while(!pq.empty()) {
            auto [weight, node]= pq.top();
            pq.pop();
            if(weight > dist[node]) continue;

            for(auto [edge_weight, neighbor]: graph[node]) {
                int updated_dist= weight+ edge_weight;
                if(updated_dist < dist[neighbor]) {
                    dist[neighbor]= updated_dist;
                    pq.push({updated_dist, neighbor});
                }
            }
        }

        int ans = 0;
        for(int i = 1; i <= n; ++i) {
            if(dist[i] == 1e9) return -1;
            ans = max(ans, dist[i]);
        }

        return ans;
    }
};