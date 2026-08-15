class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> graph(n + 1);
        for(int i = 0; i < times.size(); ++i) {
            int source = times[i][0];
            int target = times[i][1];
            int time = times[i][2];
            graph[source].push_back({target, time});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<int> dist(n + 1, 1e9);
        
        dist[k] = 0;
        pq.push({dist[k], k});

        while(!pq.empty()) {
            auto [distance, node] = pq.top(); 
            pq.pop();

            if (distance > dist[node]) continue; // distance and dist[node] won't be equal as in priority quque {dist[node], node} is pushed multiple times but dist[node] contain only the updated smallest value

            for(auto& neighbor : graph[node]) {
                int target = neighbor.first;
                int time = neighbor.second;

                if(distance + time < dist[target]) {
                    dist[target] = distance + time;
                    pq.push({dist[target], target});
                }
            }
        }

        int max_time = 0;
        for(int i = 1; i <= n; ++i) {
            if(dist[i] == 1e9) return -1;
            max_time = max(max_time, dist[i]);
        }

        return max_time;
    }
};



/*
**Unweighted Graphs (Fewest Steps / Hops)**

* **BFS (Breadth-First Search):** Guarantees the **shortest path** in terms of edge count. Explores level-by-level outward from the start node ($\mathcal{O}(V + E)$).
* **DFS (Depth-First Search):** Finds **any path** by diving deep along a branch before backtracking. Best for checking reachability or listing all paths ($\mathcal{O}(V + E)$).
* **Bidirectional BFS:** Runs two concurrent BFS traversals—one forward from the start node and one backward from the end node—meeting in the middle to search much faster.

**Weighted Graphs (Single-Source: One Start Node $\to$ End Node)**

* **Dijkstra's Algorithm:** Guarantees the **shortest path** by total cost on graphs with non-negative edge weights using a priority queue ($\mathcal{O}((V + E) \log V)$).
* **A* Search:** An optimized version of Dijkstra that uses a heuristic (like straight-line distance to the end node) to steer search directly toward the target.
* **Bellman-Ford Algorithm:** Finds the shortest path even when edges have **negative weights**, and detects negative weight cycles ($\mathcal{O}(V \cdot E)$).

**Weighted Graphs (All-Pairs: Every Node $\to$ Every Node)**

* **Floyd-Warshall Algorithm:** Computes shortest paths between **all pairs of nodes** simultaneously using dynamic programming ($\mathcal{O}(V^3)$). Ideal when you need to query distances between multiple start and end node pairs in $\mathcal{O}(1)$ time.

**Directed Acyclic Graphs (DAGs)**

* **Topological DP (DAG Shortest/Longest Path):** Sorts the graph topologically, then relaxes edges in that exact order to find shortest or longest paths in linear time ($\mathcal{O}(V + E)$).

---

### Quick Decision Guide

| Goal / Graph Type | Recommended Algorithm | Time Complexity |
| --- | --- | --- |
| Unweighted & Shortest Steps | **BFS** | $\mathcal{O}(V + E)$ |
| Just checking if any path exists | **DFS** | $\mathcal{O}(V + E)$ |
| Positive Weights & Shortest Path | **Dijkstra** | $\mathcal{O}((V + E) \log V)$ |
| Grid/Map Navigation to Target | **A*** | Depends on heuristic |
| Negative Edge Weights Present | **Bellman-Ford** | $\mathcal{O}(V \cdot E)$ |
| All Start/End Pairs ($V \le 400$) | **Floyd-Warshall** | $\mathcal{O}(V^3)$ |
| Shortest Path on a DAG | **Topological DP** | $\mathcal{O}(V + E)$ |
*/