// class Solution {
// public:
//     int strangePrinter(string s) {
//         int n= s.size();
//         vector<vector<int>> (n, vector<int> (n, INT_MAX);

//         for(int length=1;length<n;++length) {
//             for(int left=0;left<n;++left) {
//                 int right= left+length-1;
//                 dp[left][right]= 1;
//                 for(int mid=left;left<right;++mid) {
//                     if(s[left] != s[right]) {
//                         dp[left][right]= min(dp[left][right], dp[left][mid] + dp[mid+1][right]);
//                     } 
//                 }
//             }
//         }

//         return dp[0][n-1];
//     }
// };


// class Solution {
// public:
//     int strangePrinter(string s) {
//         int n = s.size();
//         vector<vector<int>> dp(n, vector<int>(n, 0));

//         // Base case: length 1 takes 1 turn
//         for (int i = 0; i < n; i++) {
//             dp[i][i] = 1;
//         }

//         for (int length = 2; length <= n; ++length) {
//             for (int left = 0; left < n; ++left) {
//                 int right = left + length - 1;
//                 if (right >= n) break;

//                 // Step 1: Default baseline (assume extra turn needed)
//                 dp[left][right] = dp[left][right - 1] + 1;

//                 // Step 2: Try all mid split points
//                 for (int mid = left; mid < right; ++mid) {
//                     dp[left][right] = min(dp[left][right], dp[left][mid] + dp[mid + 1][right]);
//                 }

//                 // Step 3: Explicitly apply the boundary-matching optimization!
//                 // If the outer characters match, we get the end character for free,
//                 // so it costs the exact same as dp[left][right - 1].
//                 if (s[left] == s[right]) {
//                     dp[left][right] = min(dp[left][right], dp[left][right - 1]);
//                 }
//             }
//         }

//         return dp[0][n - 1];
//     }
// };


class Solution {
public:
    int solve(string& s, int i, int j, vector<vector<int>>& dp){
        if(i>j) return 0;
        if(dp[i][j]!=-1) return dp[i][j];
        char first = s[i];
        int ans = 1+solve(s,i+1,j,dp);
        for(int k=i+1;k<=j;k++){
           if(s[k]==first){
            int a = solve(s,i,k-1,dp) + solve(s,k+1,j,dp);
            ans = min(ans, a);
           }
        }
        return dp[i][j] = ans;
    }
    int strangePrinter(string s) {
        int n = s.length();
        vector<vector<int>>dp(n,vector<int>(n,-1));
        return solve(s,0,n-1,dp);
    }
};