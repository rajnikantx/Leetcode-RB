// class Solution {
/*
PLAN: choices are all the eligible cities
2D dp[i][j] of city and fuel which stores no. of ways to go to city i with j fuel
but what about start and finish cities
this wont work as this dont handle the start, finish, i though this considering that entire dp will be automatically stores the result from that start 

now i think we need 3d dp: city i, city j, fuel, each box storing no. of ways from city i to j with j fuel left
then using the dp result as bridge to find the total no. of ways from start to finish

i also thought of using graph -> but if we use graph, then how can we chose the loop ending point, as there is multiple ways, then i dont see any exit condition for loop -> when fuel got empty
*/
// public:
//     int countRoutes(vector<int>& locations, int start, int finish, int fuel) {
//         int n= locations.size();
//         vector<vector<int>> dp(n, vector<int> (fuel+1, 0)); // dp[i][k]= no. of ways to go from city i to finish cities with k fuel left

//         for(int i=0;i<n;++i) {
//             for(int j=0;j<n;++j) {
//                 if(i==j) continue;
//                 int fuelNeeded= abs(locations[i]-locations[j]);
//                 for(int k=0;k<=fuel;++k) {
//                     if(fuelNeeded>=k) {
//                         dp[i][k]= 1+ dp[i][fuelNeeded];
//                     } 
//                 }
//             }
//         }
//     }
// };

class Solution {
public:
    int countRoutes(vector<int>& locations, int start, int finish, int fuel) {
        int n = locations.size();
        int MOD = 1e9 + 7;

        // dp[i][k] = ways to reach 'finish' starting from city 'i' with 'k' fuel remaining
        vector<vector<int>> dp(n, vector<int>(fuel + 1, 0));

        // Fuel MUST be the outer loop (build from 0 fuel up to total fuel)
        for (int k = 0; k <= fuel; ++k) {
            for (int i = 0; i < n; ++i) {
                
                // Base Case: If we are at finish city, we have 1 valid route (staying put)
                if (i == finish) {
                    dp[i][k] = 1;
                }

                // Try moving to every other city 'j'
                for (int j = 0; j < n; ++j) {
                    if (i != j) {
                        int fuelNeeded = abs(locations[i] - locations[j]);
                        
                        // Valid move: fuelNeeded MUST be <= current fuel 'k'
                        if (fuelNeeded <= k) {
                            dp[i][k] = (dp[i][k] + dp[j][k - fuelNeeded]) % MOD;
                        }
                    }
                }
            }
        }

        // Answer is starting at 'start' city with initial 'fuel'
        return dp[start][fuel];
    }
};