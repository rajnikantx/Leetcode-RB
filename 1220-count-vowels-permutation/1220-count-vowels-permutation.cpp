#include <vector>

using namespace std;

class Solution {
    // FIX: Replaced parentheses with '=' to fix the in-class initialization error
    vector<char> vowels = {'a', 'e', 'i', 'o', 'u'};
    int MOD = 1000000007; 

    int getIdx(char c) {
        if (c == 'a') return 0;
        if (c == 'e') return 1;
        if (c == 'i') return 2;
        if (c == 'o') return 3;
        return 4; 
    }

public:
    int countVowelPermutation(int n) {
        vector<vector<int>> memo(n + 1, vector<int>(5, -1));
        
        long long totalStrings = 0;
        for (char v : vowels) {
            totalStrings = (totalStrings + dfs(n, 1, v, memo)) % MOD;
        }
        
        return totalStrings;
    }

    int dfs(int n, int len, char curr, vector<vector<int>>& memo) {
        if (len == n) {
            return 1;
        }

        int currIdx = getIdx(curr);
        if (memo[len][currIdx] != -1) {
            return memo[len][currIdx];
        }

        long long totalStrings = 0;
        
        if (curr == 'a') {
            totalStrings = dfs(n, len + 1, 'e', memo) % MOD;
        }
        else if (curr == 'e') {
            totalStrings = (dfs(n, len + 1, 'a', memo) + dfs(n, len + 1, 'i', memo)) % MOD;
        }
        else if (curr == 'i') {
            totalStrings = ((long long)dfs(n, len + 1, 'a', memo) + 
                            dfs(n, len + 1, 'e', memo) + 
                            dfs(n, len + 1, 'o', memo) + 
                            dfs(n, len + 1, 'u', memo)) % MOD;
        }
        else if (curr == 'o') {
            totalStrings = (dfs(n, len + 1, 'i', memo) + dfs(n, len + 1, 'u', memo)) % MOD;
        }
        else if (curr == 'u') {
            totalStrings = dfs(n, len + 1, 'a', memo) % MOD;
        }

        return memo[len][currIdx] = totalStrings;
    }
};
