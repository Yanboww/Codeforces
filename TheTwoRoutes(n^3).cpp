/* 601A

Approach: 2 state tracking BFS. When traversing using BFS, store both the location of the train
and the bus. The answer will be the first state with both at n.
    - By storing the states of both the train and the bus, we can take consideration to both at the
    same time. This is allows us to prevent trains and buses being in the same town by directly comparing
    their states and preventing it during state transitions. Otherwise, they can traverse similarly to
    a normal BFS.
    - To traverse, we will split the transitions of the bus and trains to maintain a O(n) transition inside
    the while loop into steps. Since I am still going to all possible edges and I do not repeat steps, I 
    should maintain O(n^2) outer while loop while still slowly testing all valid pairs.
        - Depending on the step, I will move the bus or train. The steps always alternate so it is the same
        as a O(n^2) loop for all possible edges since neither the train nor bus can move multiple times in a
        row.
        - If a transport is already at town n, we just skip the current step and immediately alternate to the
        other transport without moving the current one.
    - We need a visted table for BFS to ensure efficiency and avoiding duplicate work. To do this, we
    will use a 3D visited table (n^2 space) representing [rail town][bus town][step]. We will
    also use this to extract or answer where the result is in the state where both rail and bus towns
    are n at either step ([n][n][1 or 0])
*/

#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <queue>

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

    std::vector<std::vector<std::vector<int>>> visited(n+1,std::vector<std::vector<int>>(n+1, std::vector<int>(2,-1)));
    visited[1][1][0] = 0;

    std::queue<std::vector<int>> bfs;
    //rail, bus, rtime, btime, step
    bfs.push({1,1,0,0,0});

    while(!bfs.empty()){
        std::vector<int> s = bfs.front(); 
        bfs.pop();

        int step = s[4];

        if(s[step] == n){
            s[4] ^= 1;
            if(visited[s[0]][s[1]][s[4]] == -1){
                visited[s[0]][s[1]][s[4]] = std::max(s[2],s[3]);
                bfs.push(s);
            }
        } else{
            s[2+step] ++; s[4] ^= 1;
            for(int next : (step ? bus[s[1]] : rail[s[0]])){
                int r = (step ? s[0] : next);
                int b = (step ? next : s[1]);

                if(step == 1 && r == b && r != n) continue;

                if(visited[r][b][s[4]] != -1) continue; 
                visited[r][b][s[4]] = std::max(s[2],s[3]);

                s[step] = next;
                bfs.push(s);
            }
        }

        if(visited[n][n][0] != -1) break;
    }

    std::cout << visited[n][n][0] << "\n";
}