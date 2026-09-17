class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        vector<vector<vector<int>>> memo(strs.size(), vector<vector<int>> (m+1, vector<int> (n+1, -1)));

        return dfs(strs, 0, m, n, memo);
    }

    int dfs(vector<string>& strs, int idx, int m, int n, vector<vector<vector<int>>>& memo) {
        if(idx>= strs.size()) return 0;

        if(memo[idx][m][n] != -1) return memo[idx][m][n];
        
        pair<int, int> count= countZerosOnes(strs[idx]);

        int choice1= dfs(strs, idx+1, m, n, memo);

        int choice2= 0;
        if(m>= count.first && n>=count.second) {
            choice2= 1+ dfs(strs, idx+1, m-count.first, n-count.second, memo);
        }

        return memo[idx][m][n]= max(choice1, choice2);
    }

    pair<int, int> countZerosOnes(string s) {
        int noOfZeros=0;
        int noOfOnes=0;

        for(int i=0;i<s.size();++i) {
            if(s[i] == '0') noOfZeros++;
            else noOfOnes++;
        }

        return {noOfZeros, noOfOnes};
    }
};