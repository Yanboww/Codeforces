/* 1398C
Approach: Iterate through the array a. Use a lazy offset to store the current sum of every subarray ending at i.
Then, using a hashmap to store the count of these sums, find the expected sum of previous subarrays required such 
that adding the current element results in a total sum of 0. We will store the sum of these occurences as the result.
    - We calculate the contributions of the current element as a[i] - 1 because every element by itself already has a
    length of 1, meaning that we expect a value of exactly 1 for a good array. By calculating a[i] - 1, we get the difference
    from the ideal where 0 means the subarray is already ideal (good). This allows us to determine the goodness based on 
    how off it is from what we want.
    - The lazy offset approach mimics for an index r every subarray ending at r-1 with a starting point at any previous index.
    by account for it using a prefix.
        Ex:
            0 1 2 3 (these are transformed values after we already accounted for the -1)
            at index 3, we would have already found:
                - (0-2) : 0 + 1 + 2 = 3
                - (1-2) : 1 + 2 = 3
                - (2-2) : 2 = 2
            The lazy offset instead does the following:
            total offset : 3
                - (0-2) : 0 (base is based on previous offset)
                - (1-2) : 0
                - (2-2) : -1
    - Now that we essentially sinulated the sum of every subarray ending at i-1, we can do a comprehensive search for all good
    subarrays ending at index i by seeing which of the previous subarrays when added with the contribution of the current index
    would result in 0.
        - Note that we also need to account for single element subarrays seperately since they are not in the map yet. We want
        to account for cases where subarray can be good even without matching any previous sums.
*/

#include <iostream>
#include <unordered_map>
typedef long long ll;

int main(){
    int t; std::cin >> t;

    while(t--){
        int n; std::cin >> n;
        std::string s; std::cin >> s;

        std::unordered_map<ll,ll> diff;
        ll res = 0, offset = 0;
        for(int i = 0; i < n; i++){
            ll contri = s[i] - '0' - 1;
            //if contri = 0, then a[i] is a good subarray
            if(contri == 0) res++; 
            //lazy offset means expected is a number subtracted by the offset
            ll expected = -contri - offset; 

            res += diff[expected];
            //-offset actually means we are adding contri (start a new suffix here)
            //-offset + (offset + contri) -> actual value added
            diff[-offset]++;
            offset += contri;
        }

        std::cout << res << "\n";
    }

    return 0;
}