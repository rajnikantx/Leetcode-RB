// class Solution {
// public:
//     int countPaths(int n, vector<vector<int>>& roads) {
//         int n= roads.size();

//         vector<pair<int, int>> graph(n);
//         for(auto road: roads) {
//             int from= road[0];
//             int to= road[1];
//             int time= road[2];

//             graph[from].push_back({to, time});
//             graph[to].push_back({from, time});
//         }

//         vector<int> min_time(n, 1e9);
//         total_time[0]= 0;

//         priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
//         pq.push({min_time[0], 0});

//         vector<int> ways(n, 0);

//         while(!pq.empty()) {
//             auto [total_time, node]= pq.top();
//             pq.pop();
//             if(total_time==min_time[node]) ways[node]++;
//             if(total_time > min_time[node]) continue;

//             for(auto [neighbor, time]: graph[node]) {
//                 int updated_time= min_time[node] + time;
//                 if(updated_time < min_time[neighbor]) {
//                     pq.push({updated_time, node});
//                 }
//             }
//         }

//         return ways[n-1];
//     }
// };


class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        // ERROR: 'int n = roads.size()' redefined the function parameter 'n' with the edge count.
        // FIX: Removed this line so 'n' remains the total number of nodes.

        int MOD = 1e9 + 7; // FIX: Added modulo value required by the problem.

        // ERROR: 'vector<pair<int, int>> graph(n)' created a 1D list instead of a 2D adjacency list.
        // FIX: Changed to 'vector<vector<pair<int, long long>>>' to represent node -> list of {neighbor, weight}.
        vector<vector<pair<int, long long>>> graph(n);
        for (const auto& road : roads) {
            int from = road[0];
            int to = road[1];
            long long time = road[2]; // FIX: Used 'long long' to prevent 32-bit integer overflow.

            graph[from].push_back({to, time});
            graph[to].push_back({from, time});
        }

        // ERROR: Path weights can sum up to ~2 * 10^11, overflowing 32-bit int and 1e9 infinity.
        // FIX: Used 'long long' and 1e18 as infinity.
        vector<long long> min_time(n, 1e18);
        
        // ERROR: 'total_time[0] = 0' used an undeclared variable name.
        // FIX: Updated 'min_time[0] = 0'.
        min_time[0] = 0;

        // ERROR: 'ways' vector initialized to 0 without setting the starting node base case.
        // FIX: Set 'ways[0] = 1' (there is exactly 1 way to start at node 0).
        vector<int> ways(n, 0);
        ways[0] = 1;

        // FIX: Priority queue uses pair<long long, int> storing {distance, node}.
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
        pq.push({0, 0});

        while (!pq.empty()) {
            auto [total_time, node] = pq.top();
            pq.pop();

            // ERROR: 'ways[node]++' on pop is incorrect because path counts are accumulated during relaxation.
            // FIX: Removed 'ways[node]++' and kept only the stale state filter.
            if (total_time > min_time[node]) continue;

            for (auto& [neighbor, time] : graph[node]) {
                long long updated_time = total_time + time;

                // Case 1: Found a strictly shorter path to 'neighbor'
                if (updated_time < min_time[neighbor]) {
                    min_time[neighbor] = updated_time;
                    
                    // FIX: Neighbor inherits the exact number of ways from the current node.
                    ways[neighbor] = ways[node]; 

                    // ERROR: 'pq.push({updated_time, node})' pushed 'node' instead of 'neighbor'.
                    // FIX: Pushed 'neighbor' into the queue.
                    pq.push({updated_time, neighbor});
                } 
                // ERROR: Missing handling for equal shortest paths.
                // FIX: Case 2: Found another path reaching 'neighbor' with the exact same minimal distance.
                else if (updated_time == min_time[neighbor]) {
                    // Accumulate current node's ways into neighbor's ways
                    ways[neighbor] = (ways[neighbor] + ways[node]) % MOD;
                }
            }
        }

        return ways[n - 1];
    }
};