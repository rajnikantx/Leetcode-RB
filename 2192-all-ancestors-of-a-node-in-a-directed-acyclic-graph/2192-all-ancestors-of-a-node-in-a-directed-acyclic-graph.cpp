#include <vector>
#include <unordered_set>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        vector<vector<int>> v(n);
        vector<int> degree(n, 0); // Fixed typo: 'h' changed to 'n'
        vector<unordered_set<int>> ans(n);
        queue<int> q;

        for(int i = 0; i < edges.size(); ++i) {
            int a = edges[i][0];
            int b = edges[i][1];

            v[a].push_back(b);
            degree[b]++;
        }

        for(int i = 0; i < n; ++i) {
            if(degree[i] == 0) q.push(i);
        }

        while(!q.empty()) {
            int curr = q.front();
            q.pop();

            // Pass ancestors from 'curr' to all its direct children
            for(int child : v[curr]) {
                // 1. Add all ancestors of 'curr' to 'child'
                for(int ancestor : ans[curr]) {
                    ans[child].insert(ancestor);
                }
                // 2. Add 'curr' itself as a direct ancestor to 'child'
                ans[child].insert(curr);

                // Kahn's standard reduction
                degree[child]--;
                if(degree[child] == 0) {
                    q.push(child);
                }
            }
        }

        // Convert the unordered_sets into a sorted 2D vector for the final output
        vector<vector<int>> finalAns(n);
        for(int i = 0; i < n; ++i) {
            finalAns[i] = vector<int>(ans[i].begin(), ans[i].end());
            sort(finalAns[i].begin(), finalAns[i].end()); // LeetCode requires sorted order
        }

        return finalAns;
    }
};


// for each node, whether create adjacency map of incoming or outgoing?
// for solving with kahn's approach we need to use incoming edges for each node