//707A

#include <iostream>

int main(){
    int n,m; std::cin >> n >> m;

    bool bnw = true;
    for(int i = 0; i < n*m; i++){
        char c; std::cin >> c;

        if(c != 'B' && c != 'W' && c != 'G'){
            bnw = false;
        }
    }

    std::cout << (bnw ? "#Black&White\n" : "#Color\n");
}