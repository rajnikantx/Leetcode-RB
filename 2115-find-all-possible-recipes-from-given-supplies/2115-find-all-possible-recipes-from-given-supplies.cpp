class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        unordered_map<string, vector<string>> graph;
        unordered_map<string, int> in_degree;

        for(int i=0;i<ingredients.size();++i) {
            for(int j=0;j<ingredients[i].size();++j) {
                graph[ingredients[i][j]].push_back(recipes[i]);
                in_degree[recipes[i]]++;
            }
        }

        queue<string> q;
        for(int i=0;i<supplies.size();++i) {
            q.push(supplies[i]);
        }

        vector<string> ans;
        while(!q.empty()) {
            string node= q.front();
            q.pop();

            for(string neighbor: graph[node]) {
                in_degree[neighbor]--;
                if(in_degree[neighbor]==0) {
                    q.push(neighbor);
                    ans.push_back(neighbor);
                }
            }
        }

        return ans;
    }
};