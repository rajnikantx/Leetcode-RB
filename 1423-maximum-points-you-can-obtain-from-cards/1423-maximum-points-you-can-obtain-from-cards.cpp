class Solution {
public:
    int maxScore(vector<int>& cardPoints, int k) {
        int n= cardPoints.size();
        int lsum= 0;
        int ans= 0;

        for(int i=0;i<k;++i) lsum+= cardPoints[i];
        ans= lsum;

        int rsum= 0;
        int rindex= n-1;
        for(int i=k-1;i>=0;--i) {
            lsum-= cardPoints[i];
            rsum+= cardPoints[rindex];
            rindex--;

            ans=max((lsum+rsum), ans);
        }

        return ans;
    }
};



// class Solution {
// public:
//     int maxScore(vector<int>& cardPoints, int k) {
//         int n= cardPoints.size();
//         int windowSize= n- k;

//         int totalSum= 0;
//         for(int i=0;i<cardPoints.size();++i) totalSum+= cardPoints[i];

//         int left= 0;
//         int sum= 0;
//         int minSum= 1e9;
//         for(int right= 0;right<n;++right) {
//             sum+= cardPoints[right];

//             if(right-left+1 > windowSize) {
//                 sum-= cardPoints[left];
//                 left++;
//             }

//             if(right- left+1 == windowSize) {
//                 minSum= min(minSum, sum);
//             }
//         }

//         return totalSum- minSum;
//     }
// };