class Solution {
public:
    int longestCycle(vector<int>& edges) {
        int n= edges.size();
        vector<bool> visited(n, false);
        unordered_map<int, int> lastVisited;

        int count= 0;
        int ans= -1;
        for(int i=0;i<edges.size();++i) {
            if(visited[i]) continue;

            lastVisited.clear(); 
            count= 0;
            int node= i;
            // lastVisited[node]= count;

            while(!visited[node] && node != -1) {
                visited[node]= true; // FIX 2
                lastVisited[node]= count; // FIX 3
                int neighbor= edges[node];
                if(neighbor == -1) break; // FIX 1

                count++;

                // if(visited[neighbor]) {
                //     ans= max(ans, count- lastVisited[neighbor]);
                //     break;
                // }
                if (lastVisited.count(neighbor)) {
                    ans = max(ans, count - lastVisited[neighbor]);
                    break;
                }
                
                node= neighbor;
            }
        }

        return ans;
    }
};