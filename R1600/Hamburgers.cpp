/* 371C
Approach: Binary search on the number of hamburgers. For each search, simply calculate
the cost. If it is less or equal than the rubles we have, then it is possible. Otherwise,
it is not possible. Just find the maximum number such that the first condition is true.
*/

#include <iostream>
#include <vector>
typedef long long ll;

int main(){
    std::string s; std::cin >> s;\
    int nb,ns,nc;
    std::cin >> nb >> ns >> nc;
    int pb,ps,pc;
    std::cin >> pb >> ps >> pc;
    ll r; std::cin >> r;

    std::vector<int> per(3,0);
    for(char c : s){
        if(c == 'B') per[0]++;
        else if(c == 'S') per[1]++;
        else per[2]++;
    }
    
    ll lo = 0, hi = 2e12;
    ll res = 0;

    while(lo <= hi){
        ll mid = (lo+hi)/2;

        ll reqB = std::max(per[0] * mid - nb, 0ll);
        ll reqS = std::max(per[1] * mid - ns, 0ll);
        ll reqC = std::max(per[2] * mid - nc, 0ll);

        ll cost = reqB * pb + reqS * ps + reqC * pc;

        if(r >= cost){
            res = mid;
            lo = mid + 1;
        } else hi = mid - 1;
    }

    std::cout << res << "\n";
}