/*
Input: n nodes, cost of linking i node to j node and k > 0 that represents max connections each node can have
Constrains:
    - Each node cannot have more than k links
    - The cost of linking should be minimal
Output: Minimum cost
*/

/*
Pseudo-Codigo:

best = infinite

function Ze(v, C)

    // Caso Base
    if sum(visited) = n
        if best > c
            best = c
        return

    for i = 1, ..., n
        if visited[i] = False
            for j = 1, ..., n
                if visited[j] = True
                    visited[i] = True
                    if(links[j] < k)
                        links[i]++; links[j]++;
                        Ze(v+1, C+C[i,j])
                        visited[i] = False
                        links[i]--; links[j]--;


*/

/*

- In order to reduce costs, the amount of cable used should be the least possible.
- The maximum number of point-to-point links from a node in the network is bounded by some value. 


INPUT:

Each test case starts with the number of network nodes (n), the number of feasible point-to-point 
links (m) and the maximum number of feasible point-to-point links for any node (k). Then, m lines follow. 
Each line contains three integers: the first two correspond to the network nodes IDs for which a point-to-point 
link can be established, and the third corresponds to the cost of establishing the link with cable. 
Note that your program cannot add a point-to-point link that is not considered to be feasible 
(for instance, breaking the tree structure or exceeding the bound on the number of allowed links). 
Also, any node can be the root.
*/

#include <iostream>
#include <map>
#include <climits>
#include <vector>
#include <algorithm>

int best_cost = INT_MAX;

int min_cost(int n, int k, const std::vector<std::vector<std::pair<int, int>>>& graph, std::vector<int>& visited, std::vector<int>& links, int current_cost) {

    if (current_cost >= best_cost){
        return best_cost;   // backtracking
    }

    int count_visited = 0;
    for (int i = 0; i < n; ++i) {
        if(visited[i] == 1){
            count_visited++;
        }
    }
    if(count_visited == n){
        if(current_cost < best_cost){
            best_cost = current_cost;
        }
        return best_cost;
    }
    for (int i = 0; i < n; ++i) {
        if(visited[i] == 0){
            visited[i] = 1;
            for(const auto& p : graph[i]){
                int j = p.first;
                int c = p.second;
                if(visited[j] == 1 && links[j] < k && links[i] < k){
                    links[i]++;
                    links[j]++;
                    min_cost(n, k, graph, visited, links, current_cost + c);
                    links[i]--;
                    links[j]--;
                }
            }
            visited[i] = 0;
        }
    }
    return best_cost;
}

int main(){
    int n, m, k;

    while (std::cin >> n >> m >> k) {
        int result = INT_MAX;
        best_cost = INT_MAX;
        std::vector<std::vector<std::pair<int,int>>> graph(n);
        for (int i = 0; i < m; ++i) {
            int u, v, cost;
            std::cin >> u >> v >> cost;
            --u; --v;
            graph[u].push_back({v, cost});
            graph[v].push_back({u, cost});
        }

        for (int i = 0; i < n; ++i){
            std::sort(graph[i].begin(), graph[i].end(), [](const auto& a, const auto& b) {
                return a.second < b.second;
            });
        }

        std::vector<int> visited(n, 0);
        std::vector<int> links(n, 0);

        for (int i = 0; i < n; ++i) {
            visited[i] = 0;
            links[i] = 0;
        }

        for (int i = 0; i < n; ++i) {
            visited[i] = 1;
            result = min_cost(n, k, graph, visited, links, 0);
            visited[i] = 0;
        }

        if(result == INT_MAX){
            std::cout << "NO WAY!" << std::endl;
        }
        
        else{
            std::cout << result << std::endl;
        }
    }
    return 0;
}