/*
LOGIC DOCUMENTATION:-
move index by 1 for both when equal
otherwise take maximum by increasing one from either
*/

// class Solution {
// // ATTEMPT 1
// public:
//     int longestCommonSubsequence(string text1, string text2) {
//         int n= text1.size();
//         int m= text2.size();

//         vector<vector<int>> dp(n, vector<int>(m, 0));

//         for(int i=0;i<n;++i) { // no need for this, already initialized to 0
//             dp[i][0]=0;
//         }

//         for(int i=0;i<m;++i) { // no need for this, already initialized to 0
//             dp[0][i]=0;
//         }

//         if(text1[0]== text2[0]) dp[0][0]=1; // for edges cases, my method was to use padding, instead of using hardcoded
//         else dp[0][0]=0;
        
//         for(int i=1;i<n;++i) {
//             for(int j=1;j<m;++i) {
//                 if(text1[i]==text2[j]) {
//                     dp[i][j]= dp[i][j-1] + 1; // it should be dp[i-1][j-1], was obvious when think of the choices and decison method, should use choice and decison method from memoization for recurrence relation , but when optimization , we need to think in forward itertive way
//                 } else {
//                     dp[i][j]= dp[i][j-1]; // it should be dp[i-1][j-1], was obvious when think of the choice and decisioin method,
//                 }
//             }
//         }

//         return dp[n-1][m-1];
//     }
// };

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m= text1.size();
        int n= text2.size();

        vector<vector<int>> dp(m+1, vector<int>(n+1, 0));

        for(int i=1;i<=m;++i) {
            for(int j=1;j<=n;++j) {
                if(text1[i-1] == text2[j-1]) {
                    dp[i][j]= dp[i-1][j-1] + 1;
                } else {
                    dp[i][j]= max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }

        return dp[m][n];
    }
};