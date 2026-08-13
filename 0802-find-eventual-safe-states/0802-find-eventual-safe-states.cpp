/*
LOGIC DOCUMENTATION :-
primary instinct wat to explore all the neighbours of a node and further and check whether it lead to terminal and safe node only or not.

secondary is to already start confirming the termianal and safe node and then store that in a set and then for the node simply check whether their neighbour is present in that list or not.
for this, we need to proceed the nodes in kahn's order.

since terminal those, which has no outgoing edges,
we need to reverse the graph in order to find the safe node


main principle is that instead of starting from a node and then look for safe node, we will start from safe or terminal node and then check which node's indegree becomes zero.
*/

class Solution { 
public: 
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) { 
        int total_nodes = graph.size(); 
        
        vector<int> reversed_in_degree(total_nodes, 0); 
        vector<vector<int>> reversed_graph(total_nodes); 
        
        for (int u = 0; u < total_nodes; ++u) { 
            for (int v : graph[u]) { 
                reversed_graph[v].push_back(u); 
                reversed_in_degree[u]++; 
            } 
        } 
        
        queue<int> safe_nodes_queue; 
        for (int i = 0; i < total_nodes; ++i) { 
            if (reversed_in_degree[i] == 0) { 
                safe_nodes_queue.push(i); 
                // safe_nodes.push_back(i); // Kept inside the initial if block
            } 
        } 
        
        vector<int> safe_nodes;
        
        while (!safe_nodes_queue.empty()) { 
            int current_node = safe_nodes_queue.front(); 
            safe_nodes_queue.pop(); 
            safe_nodes.push_back(current_node);
            
            for (int neighbor : reversed_graph[current_node]) { 
                reversed_in_degree[neighbor]--; 
                
                if (reversed_in_degree[neighbor] == 0) { 
                    safe_nodes_queue.push(neighbor); 
                    // safe_nodes.push_back(neighbor); // Kept inside the neighbor if block
                } 
            } 
        } 
        
        sort(safe_nodes.begin(), safe_nodes.end());
        return safe_nodes;
    } 
};



// if we consider each i till n as nodes and respectve graph[i] as its neighbours. 
// then to find the safe node, take elements of graph as node and 
// then further check if that is safe or not.
// if solving in this way, it will cause tle.(1 while, 2 for)

// the thing is that safe node is present in the neighbours list, which makses it difficult
// to track down the safe list.
// so we are gonna flip the mapping, and make the safe list as the nodes and look for inward edges instead of outgoing edges, and apply the kahns algorithm.

// to apply algorithm, we need adjacency list, with the answer or targeted node as keys.