class Solution {
// DFS
// DFS automatically provides the topological order because it uses a post-order processing strategy. This means a node is only added to the result stack after every single path leading out of it has been fully explored
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adjList(numCourses);

        for(int i = 0; i < prerequisites.size(); ++i) {
            int course = prerequisites[i][0];
            int pre = prerequisites[i][1];

            adjList[pre].push_back(course);
        }

        vector<int> visited(numCourses, 0);
        vector<int> result;

        for(int i = 0; i < numCourses; ++i) {
            if(visited[i] == 0) {
                if (dfs(numCourses, i, adjList, visited, result)) {
                    return {}; 
                }
            }
        }

        reverse(result.begin(), result.end());
        return result;
    }

    bool dfs(int numCourses, int node, vector<vector<int>>& adjList, vector<int>& visited, vector<int>& result) {
        visited[node] = 1; 

        for(int neighbor : adjList[node]) {
            if(visited[neighbor] == 1) {
                return true; 
            }
            if(visited[neighbor] == 0) {
                if (dfs(numCourses, neighbor, adjList, visited, result)) {
                    return true;
                }
            }
        }

        visited[node] = 2; 
        result.push_back(node); 
        return false;
    }
};

/*
LOGIC DOCUMENTATION:-
using kahn to get the the node in dependency order
the node with smaller dependency is handled first and so on.
since, course depends on pre.
so, we will get indegree of each course, 
and then handle the course with least indegree 
then its neighbours from adjacency list( pre -> course).

we didnt get the indegree of 'pre' , because course depends on pre.
so we have to get indegree of those who is dependent on others.
and adjacency list will be (pre-> course), instead of (course-> pre)
In graph algorithms, an edge A->B means "A unlocks B" or "A must be done before B".

we store in_degree of node who is dependent on other. (course dependent on pre)
and, dependent nodes as its neighbour (pre), which contributes to its in_degree. 
(pre is stored as neighbour of course, pre contributes to indegree of course, which sums up make total indegree count)
*/

/*
what if none of the courses has in_degree greater than zero
what does indegree[X] indicates? -> no. of incoming edges to X
*/

/*
IMPLEMENTATION MISTAKES:-
a. pushing in queue before decreasing in_degree
b. pushed in queue, even when its indegree is not zero
*/
// class Solution {
// // BFS- kahn's algo
// public:
//     vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
//         vector<vector<int>> adjList(numCourses);
//         vector<int> in_degree(numCourses);

//         for(int i=0;i<prerequisites.size();++i) {
//             int course= prerequisites[i][0];
//             int pre= prerequisites[i][1];

//             adjList[pre].push_back(course);
//             in_degree[course]++;
//         }

//         vector<int> ans;
//         queue<int> q;
//         for(int i=0;i<numCourses;++i) {
//             if(in_degree[i] == 0) {
//                 q.push(i);
//                 ans.push_back(i);
//             }
//         }

//         while(!q.empty()){
//             int course= q.front();
//             q.pop();

//             for(int neighbor: adjList[course]) {
//                 if(!in_degree[neighbor]==0) { // Once in_degree[X] hits 0, that number will never appear as a neighbor ever again.
//                     in_degree[neighbor]--;
//                     if(in_degree[neighbor]==0) {
//                         q.push(neighbor);
//                         ans.push_back(neighbor);
//                     } 
//                 }
//             }
//         }

//         if(ans.size() != numCourses) return {};

//         return ans;
//     }
// };


// No, not necessarily. A topological order does not guarantee that adjacent nodes in the output list are connected by a direct path or edge in the graph. It only guarantees that dependencies are respected, not that the nodes form a single connected path.

/*
Graph question is all about nodes and its neighbours.
From these, we derive or get the adjacency list or adjacency matrix.

Here, we have been given the node dependencies (prerequisites), and the question is asking for **any one valid execution order** out of many—where every prerequisite is completed before the task that depends on it.

From the given node connections, we will first build the adjacency list. How to build the adjacency list?
We have 2 options:

1. Keep the course as node and its prerequisites as its neighbours (`Course -> Prereq`).
2. Keep the prerequisite as node and its dependent course as its neighbours (`Prereq -> Course`).

For Kahn's algorithm, **Option 2** (`Prereq -> Course`) is best because completing a prerequisite directly tells you which dependent courses it unlocks.

Since the question is asking for the order, we **don't** pick nodes based on who has fewer or more dependents, and we **don't** need to reverse at the end. Instead, we first take the nodes that have **0 prerequisites (in-degree = 0)**. As each prerequisite is finished, we decrement the prerequisite count for its dependent courses. Whenever a dependent course hits **0 remaining prerequisites**, it gets pushed to the queue next.

**Note on Output Order:**
The order given by the algorithm **does not mean we can walk or traverse continuously from start point to end point through direct edges in that exact sequence** (adjacent nodes in the output list may not be directly connected to each other). It **only gives the order in terms of dependency**—guaranteeing that nodes on which others depend come first, so every prerequisite is cleared before its dependent course appears.


APPROACHES:-
1. kahn's algorithm(why? -> question mentions dependency and sorting with unordering weights, indicating kahn)

2. 

*/

// i first thought of using adjacency map of each coourse with prerequistes
// but, it wont handle the ordering.(i thought to pass in ascending way, but its wrong as ordering can be altered depending on the prerequisites vector)
// then i try othet things, but didnt find any valid, 
// correct: to handle order ordering, we gotta calculate order of each courses already
// and also change in direction of map(from prerequisited -> course, instead of course -> prerequisites) , so, if one node is completed, we can finalized this as the answer. 

// for tracking order, i did the before method or pushing as pair, 
// but since we already have the vector for degree, 
// use vector instead of pushing as pair to track the degree