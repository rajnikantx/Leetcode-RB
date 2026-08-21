// class Solution {
// /*
// 1. **The Mistake**
// Updating the distance arrays (`min_time` and `second_min_time`) *after popping* from the queue instead of doing it *inside the neighbor loop* before pushing.

// 2. **Why it failed (The Proof)**
// If you wait until you pop a node to update its distances, you allow hundreds of useless, longer paths to flood into the Priority Queue. By the time you pop the node and update its distance, the queue is already polluted with invalid paths, leading to wrong distance calculations and TLE (Time Limit Exceeded).

// 3. **The Correct Approach**
// * **Inside the neighbor loop:** Act as a "gatekeeper." Check if the newly calculated time beats `min_time[neighbor]` or `second_min_time[neighbor]`. Update the array **immediately** and push to the queue *only if it passes*.
// * **Outside the neighbor loop (after popping):** Only check if the popped time is stale (`total_time > second_min_time[node]`). If so, `continue` to discard it.
// */
// public:
//     int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
//         // vector<int, vector<int>> graph(n+1); // for adjacency list, whether use vector or unordered_map?
//         unordered_map<int, vector<int>> graph;
//         for(int i=0;i<=n;++i) {
//             int from= edges[i][0];
//             int to= edges[i][1];

//             graph[from].push_back(to);
//             graph[to].push_back(from);
//         }

//         vector<int> min_time(n+1, 1e9);
//         min_time[1]= 0;

//         vector<int> second_min_time(n+1, 1e8);
//         second_min_time[1]= 0;

//         priority_queue<vector<int>> pq; // (second_min, min, node)
//         pq.push({second_min_time[1], min_time[1], 1});

//         // int mimimum_time=1e9;
//         // int second_minimum_time= 1e8;


//         while(!pq.empty()) {
//             auto [total_time, node]= pq.top();
//             pq.pop();

//             if(total_time< min_time[node]) {
//                 second_min_time[node]= min_time[node];
//                 min_time[node]=total_time;
//             } else if(total_time> min_time[node] && total_time<second_min_time[node]) {
//                 second_min_time[node]= total_time;
//             } else {
//                 continue;
//             }

//             for(int neighbor: graph[node]) {
//                 int updated_time= min_time[node]+ time;
//                 if((updated_time/change)%2 == 0) {
//                     pq.push({updated_time, node});
//                 } else {
//                     pq.push({updated_time+time, node});
//                 }
//             }
//         }

//         return second_min_time[n];
//     }
// };

class Solution {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        // CHANGED: Switched to vector<vector<int>> as it is faster and more memory efficient than unordered_map
        vector<vector<int>> graph(n + 1);
        
        // CHANGED: Used range-based loop over 'edges' instead of 'i <= n' to avoid segmentation faults
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            graph[from].push_back(to);
            graph[to].push_back(from);
        }

        // CHANGED: Initialized both arrays with 1e9 (infinity)
        vector<int> min_time(n + 1, 1e9);
        vector<int> second_min_time(n + 1, 1e9);
        
        // CHANGED: Node 1 starts at time 0 for min_time only; second_min_time[1] stays 1e9 initially
        min_time[1] = 0;

        // CHANGED: Created a proper Min-Heap storing pair<time, node> so C++ sorts by time first
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        // CHANGED: Pushed initial state {0, 1} -> {time, node}
        pq.push({0, 1});

        while (!pq.empty()) {
            auto [total_time, node] = pq.top();
            pq.pop();

            // CHANGED: Stale path filter — if this popped path is worse than the node's 2nd minimum, skip it
            if (total_time > second_min_time[node]) continue;

            // CHANGED: Correct red-light wait time calculation before traversing edges
            int leave_time = total_time;

            // If current phase is RED (odd phase number)
            if ((total_time / change) % 2 == 1) { 
                int current_phase = total_time / change;
                leave_time = (current_phase + 1) * change; // Jump straight to next green light
            }

            int updated_time = leave_time + time;

            // CHANGED: Loop iterates over simple neighbor integer IDs instead of pairs
            for (int neighbor : graph[node]) {
                
                // CHANGED: 3-Tier Relaxation Logic executed on the NEIGHBOR node
                if (updated_time < min_time[neighbor]) {
                    // Case 1: New absolute best path for neighbor
                    second_min_time[neighbor] = min_time[neighbor];
                    min_time[neighbor] = updated_time;
                    pq.push({updated_time, neighbor}); // CHANGED: Pushed 'neighbor', not 'node'
                } 
                else if (updated_time > min_time[neighbor] && updated_time < second_min_time[neighbor]) {
                    // Case 2: Strictly second best path for neighbor
                    second_min_time[neighbor] = updated_time;
                    pq.push({updated_time, neighbor}); // CHANGED: Pushed 'neighbor', not 'node'
                }
            }
        }

        return second_min_time[n];
    }
};