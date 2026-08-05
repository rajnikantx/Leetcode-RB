// class Solution {
// public:
//     int climbStairs(int n) {
//         if(n<=2) return n;
//         int prevval1=1;
//         int prevval2=2;
//         int currval=0;
//         for(int i=3;i<n+1;++i) {
//             currval=prevval1 + prevval2;

//             prevval1=prevval2;
//             prevval2=currval;
//         }

//         return prevval2;
//     }
// };


class Solution {
public:
    int climbStairs(int n) {
        if(n<=2) return n;
        int twoStepsBack=1;
        int oneStepBack=2;

        for(int i=3;i<n+1;++i) {
            int currentStep=oneStepBack + twoStepsBack;
            twoStepsBack=oneStepBack;
            oneStepBack=currentStep;
        }

        return oneStepBack;
    }
};





// class Solution {
// public:
//     int climbStairs(int n) {
//         vector<int> dp(n+1);
//         // if(n==0) return 0;
//         // if(n==1) return 1;
//         // if(n==2) return 2;

//         if(n<=2) return n;
//         dp[1]= 1;
//         dp[2]= 2;
//         for(int i=3;i<n+1;++i) {
//             dp[i]= dp[i-1] + dp[i-2];
//         }

//         return dp[n];
//     }
// };