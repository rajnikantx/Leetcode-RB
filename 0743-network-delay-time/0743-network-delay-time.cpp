#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution { 
public: 
    int networkDelayTime(vector<vector<int>>& times, int n, int k) { 
        // ❌ BUG FIX 1: Removed 'int n = times.size();' because it shadows 
        // the function parameter 'n' (which is the total number of nodes).

        // ❌ BUG FIX 2: Changed type from vector<pair<int,int>> to an adjacency list: vector<vector<pair<int, int>>>.
        // Also changed size to 'n + 1' instead of 'n' because nodes are 1-indexed.
        vector<vector<pair<int, int>>> graph(n + 1); 
        
        for(size_t i = 0; i < times.size(); ++i) { 
            int source = times[i][0]; 
            int target = times[i][1]; 
            int time   = times[i][2]; 
            graph[source].push_back({target, time}); 
        } 
        
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq; 
        
        // ❌ BUG FIX 3: Changed 'q.push' to 'pq.push' to match the variable name declared above.
        pq.push({0, k}); 
        
        // ❌ BUG FIX 4: Defined 'INF' locally since it was an undeclared constant.
        const int INF = 1e9; 
        vector<int> dist(n + 1, INF); 
        dist[k] = 0; 
        
        while(!pq.empty()) { 
            auto [currentTime, node] = pq.top(); 
            pq.pop(); 
            
            // ❌ OPTIMIZATION FIX: Corrected condition logic to '>' or '<'. 
            // If currentTime is larger than what we've already found, skip it.
            if(currentTime > dist[node]) continue; 
            
            for(const auto& neighbor : graph[node]) { 
                int target = neighbor.first; 
                int time   = neighbor.second; 
                
                // ❌ BUG FIX 5: Changed 'weight' to 'time' to match your variable name defined above.
                if(dist[node] + time < dist[target]) { 
                    dist[target] = dist[node] + time; 
                    pq.push({dist[target], target}); 
                } 
            } 
        } 
        
        int maxDelay = 0; 
        for (int i = 1; i <= n; ++i) { 
            // ❌ BUG FIX 6 & 7: Changed return from string "-1;" to integer -1, 
            // and added the missing closing semicolon.
            if (dist[i] == INF) return -1; 
            maxDelay = max(maxDelay, dist[i]); 
        } 
        
        return maxDelay; 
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