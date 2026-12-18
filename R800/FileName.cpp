//978B

#include <iostream>

int main(){
    int n; std::cin >> n;
    std::string s; std::cin >> s;

    int res = 0, count = 0;
    for(int i = 0; i < n; i++){
        if(s[i] == 'x') count++;
        
        if(s[i] !='x' || i == n-1){
            res += std::max(count-2,0);
            count = 0;
        }
    }

    std::cout << res << "\n";
    return 0;
}