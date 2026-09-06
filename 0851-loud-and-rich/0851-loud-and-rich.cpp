class Solution {
// IN FIRST ATTEMPT, MY logic worked perfectly for a converging graph (where everything flows into a single node), but it breaks down on parallel paths (where different groups have absolutely no relation to each other).
public:
    vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
        int n= quiet.size();
        vector<vector<int>> graph(n);
        vector<int> in_degree(n, 0);

        for(auto edge:richer) {
            int a= edge[0];
            int b= edge[1];
            graph[a].push_back(b);
            in_degree[b]++;
        }

        vector<int> ans(n);
        for(int i = 0; i < n; ++i) {
            ans[i] = i;
        }

        queue<int> q;
        for(int i=0;i<n;++i) {
            if(in_degree[i] == 0) {
                q.push(i);
            }
        }

        while(!q.empty()) {
            int person= q.front();
            q.pop();

            for(int neighbor: graph[person]) {
                if(quiet[ans[person]] < quiet[ans[neighbor]]) {
                    ans[neighbor] = ans[person];
                }

                in_degree[neighbor]--;
                if(in_degree[neighbor] == 0) {
                    q.push(neighbor);
                    // ans[neighbor]= min(least_quiet, quiet[person]);
                }
            }
        }

        return ans;
    }
};