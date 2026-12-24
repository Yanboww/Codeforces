/* 601A 

Approach: Exploit the property of the edges of railways and roads being opposites. Then use
bfs on each mode of transportation independently to evaluate the solution.
    - If there is a rail from town i to town j, then there are no roads from town i to town j.
    This is useful because there are only two scenarios:
        - We are provided an edge for railways 1 n where the rail can go from town 1 and go directly
        to our destination at town n.
        - Or we are not provided with the edge, meaning that there must be a road between town 1 and
        town n, meaning that now the bus can go directly from town 1 to town n.
        - They are mutually exclusive
    - As such, the optimal decision would mean that the train and bus can never collide on their shortest 
    paths. As such, we can evaluate the shortest path for them individually without even needing to consider 
    any collisions.
        - If both can reach town n, return the max.
        - else return -1
*/

#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <utility>
#include <queue>

int bfs(std::unordered_map<int, std::unordered_set<int>>& edge, int init, int n){
    std::vector<int> visited(n+1,-1);
    std::queue<std::pair<int,int>> q;
    q.push({init,0}); visited[init] = 0;

    while(!q.empty()){
        std::pair<int,int> s = q.front(); q.pop();

        for(int next : edge[s.first]){
            if(visited[next] != -1) continue;;
            visited[next] = s.second+1;
            q.push({next, s.second+1});
        }
    }
    
    return visited[n];
}

int main(){
    std::ios_base::sync_with_stdio(0);
    std::cin.tie(0);

    int n,m; std::cin >> n >> m;

    std::unordered_map<int, std::unordered_set<int>> rail;
    for(int i = 0; i < m; i++){
        int u,v; std::cin >> u >> v;
        rail[u].insert(v);
        rail[v].insert(u);
    }

    std::unordered_map<int, std::unordered_set<int>> bus;
    for(int i = 1; i <= n; i++){
        for(int j = i + 1; j <= n; j++){
            if(rail[i].find(j) == rail[i].end()){
                bus[i].insert(j);
                bus[j].insert(i);
            }
        }
    }
    
    int r = bfs(rail,1,n);
    int b = bfs(bus,1,n);

    std::cout << (r == -1 || b == -1 ? -1 : std::max(r,b)) << "\n";
}