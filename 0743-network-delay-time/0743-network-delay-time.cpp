#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // 1. Graph needs to be a vector of vectors (Adjacency List)
        // graph[u] stores pairs of {weight, neighbor}
        vector<vector<pair<int, int>>> graph(n + 1);
        for(int i = 0; i < times.size(); ++i) {
            int from = times[i][0];
            int to = times[i][1];
            int weight = times[i][2];

            // Index using 'from' (source node), pushing {weight, to}
            graph[from].push_back({weight, to});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; 
        pq.push({0, k});
        
        // Initialize dist vector with infinity (1e9) so unreached nodes stay large
        vector<int> dist(n + 1, 1e9);
        dist[k] = 0;

        while(!pq.empty()) {
            // priority_queue uses top(), not front(), ends with semicolon
            auto [weight, node] = pq.top();
            pq.pop();

            if(weight > dist[node]) continue;

            // Loop over graph[node], not times[node]
            for(auto [edge_weight, neighbor] : graph[node]) {
                int updated_dist = dist[node] + edge_weight;
                
                // Relaxation step: update distance if shorter path found
                if(updated_dist < dist[neighbor]) {
                    dist[neighbor] = updated_dist;
                    pq.push({updated_dist, neighbor});
                }
            }
        }

        int ans = 0;
        // Nodes are 1-indexed (1 to n)
        for(int i = 1; i <= n; ++i) {
            if(dist[i] == 1e9) return -1; // Unreachable node
            ans = max(ans, dist[i]);
        }

        return ans;
    }
};