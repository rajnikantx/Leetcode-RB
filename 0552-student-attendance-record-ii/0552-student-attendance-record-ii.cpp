// class Solution {
// public:
//     int checkRecord(int n) {
//         vector<vector<int>> dp(n, vector<int> (3, 0));

//         for(int i=2;i<n;++i) {
//             int absent= dp[i][0] + 1;
//             int late= dp[i][1] + 1;
//             int present= dp[i][2] + 1;
//             if(dp[i][1]<2 || dp[i][2]-dp[i-2][2] != 2) {
//                 dp[i][j]
//             }

//             // MISTAKE: i was trying to make it work by using the choices itself, instad of looping over range of possible choices
//         }
//     }
// };

// class Solution {
// // dp[i][j][k]= no. of attendance count till i, with j absent and k late
// public:
//     int checkRecord(int n) {
//         vector<int> dp(n+1, vector<int> (3, vector<int> (4, 0))); // why initialized with 0?, dp[i][j][k] represents attendance count till day i with j absent and k late, 
//         // no. of possible attendnce till day i with j absent and k late, we cant tell this initially but least it can be is 0, that why i initialized with 0
        
//         // we dont need to use base condition as we are using padding in loop
//         for(int i=1;i<=n;++i) {
//             // i can handle this absent and late wthout loop, but i want to use loop to have standard solution for any no. 
//             for(int j=1;j<=2;++j) {  
//                 for(int k=1;k<=3;++k) {
//                     dp[i][j][k]= 1+ max(dp[i-1][j-1][k-1], dp[i][j-1][k-1]) % MOD;
//                 }
//             }
//         }

//         return dp[n][2][3];
//     }
// };

class Solution {
public:
    int checkRecord(int n) {
        // FIX: Corrected 3D vector syntax closure '>>>' and changed type to long long to prevent overflow
        vector<vector<vector<long long>>> dp(n, vector<vector<long long>>(2, vector<long long>(3, 0)));
        int MOD = 1e9 + 7;
        // for(int j=0;j<2;++j) {
        //     for(int k=0;k<3;++k) {
        //         dp[0][j][k]= 1;
        //     }
        // }

        dp[0][0][0] = 1;
        dp[0][1][0] = 1;
        dp[0][0][1] = 1;

        // FIX: Handle edge case for n = 1 early since the loop starts at day i = 1
        if (n == 1) return 3;

        for(int i=1;i<n;++i) {
            // dp[i][j-1][k]= dp[i-1][j-1] // i start doing this without knowing why or its need
            
            // FIX: Changed loop bounds to start from 0 to capture all legal states
            for(int j=0;j<2;++j) {
                for(int k=0;k<3;++k) {
                    
                    // FIX: Applied logical filters to shield the table from illegal data transitions
                    long long present = 0;
                    if (k == 0) {
                        present = (dp[i-1][j][0] + dp[i-1][j][1] + dp[i-1][j][2]) % MOD;
                    }

                    long long absent = 0;
                    if (k == 0 && j > 0) {
                        absent = (dp[i-1][j-1][0] + dp[i-1][j-1][1] + dp[i-1][j-1][2]) % MOD;
                    }

                    long long late = 0;
                    if (k > 0) {
                        late = dp[i-1][j][k-1];
                    }

                    dp[i][j][k] = (present + late + absent) % MOD;
                }
            }
        }

        // FIX: Added final loop to sum up all 6 valid states on the last day
        long long total = 0;
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 3; ++k) {
                total = (total + dp[n-1][j][k]) % MOD;
            }
        }

        return total;
    }
};


/*
n is of range upto 10^5, we can have max time complexity of O(n*log(n)).
for any index(from 1 to n), we need 3 states to make a decision, which can be optimized to 2 states too.
but we use range for any states, and using ranges for both will exceed the time complexity.
but what if i loop 'A' only till 2 and 'L' till 3 instead of looping over all possible range till n? (why? we will loop only what's needed to make a decsion at any index and we dont need till n)

decision of 'A' or 'L' or 'P' at any index is independent of previous or any index. this decisions helps in deciding whether to contributes it to attendance count or not
but, attendance count at any index depends on previous index.

i waste lot of time thinking to track and update the no. of absent and no. of late for each 'i' , but these are looped on the ranges and not updated/filled anywhere.
only one thing is updated/filled -> answer with states till i, j, k.

struggling with using choices:-
at each index, we have 3 options. 'a', 'p', 'l'
on using any option, how will all states be affected. implement this by changing sign
a. using present choices will reset the late=0 , to handle this , we need to take all cases when late= 0, 1, 2

making a decision like present or absent always fills the k=0 boxes , so to handle this we use if condition
the main motive behind using if condition prior, is to block the illegal paths, ensuring that only the 100% true, realistic combinations are allowed to write data into your table.
so instead of askiing what paths is legal left now, ask: what paths become illegal.

i thought of using maps, to have o(1) instead of o(n), i am not seeing any problem but i dont know how? and we dont need map
*/
