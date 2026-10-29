class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> inDegree(numCourses);
        for(int i=0;i<prerequisites.size();++i) {
            int a= prerequisites[i][0];
            int b= prerequisites[i][1];

            graph[b].push_back(a);
            inDegree[a]++;
        }

        queue<int> q;
        vector<int> ans;
        for(int i=0;i<numCourses;++i) {
            if(inDegree[i] == 0) {
                q.push(i);
            }
        }

        while(!q.empty()) {
            int node= q.front();
            q.pop();
            ans.push_back(node);

            for(int neighbor: graph[node]) {
                inDegree[neighbor]--;
                if(inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        if (ans.size() != numCourses) {
            return {};
        }

        return ans;
    }
};