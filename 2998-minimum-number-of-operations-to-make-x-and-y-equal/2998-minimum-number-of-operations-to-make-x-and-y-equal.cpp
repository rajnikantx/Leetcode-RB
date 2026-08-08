class Solution {
    // GRAPH approach -> NOT OPTIMAL
public:
    int minimumOperationsToMakeEqual(int x, int y) {
        if(x<=y) return y-x; // i missed this edge case
        queue<pair<int, int>> q;
        vector<int> visited(10011, false); // size is of 10011, as x valude ranges till 10011, considering adding 11
        q.push({x, 0});
        visited[x]= true;

        while(!q.empty()) {
            auto [number, operations]= q.front();
            q.pop();
            if(number == y) return operations;

            if(number % 11 == 0 && !visited[number/11]) {
                q.push({number/11, operations+1}); // operations++ cause inline mutation changing operaitons local variable value
                visited[number/11]= true;
            }

            if(number % 5 == 0 && !visited[number / 5]) {
                visited[number / 5] = true;
                q.push({number / 5, operations + 1});
            }

            if (number - 1 >= 0 && !visited[number - 1]) {
                visited[number - 1] = true;
                q.push({number - 1, operations + 1});
            }

            if (number + 1 < 10011 && !visited[number + 1]) {
                visited[number + 1] = true;
                q.push({number + 1, operations + 1});
            }
        }

        return -1;
    }
};


/*
we only care about the nodes and its neighbours.
since only 4 neighbours possible, so we can handle using if else, instead of using for loop.
can we solve this using bfs?
*/