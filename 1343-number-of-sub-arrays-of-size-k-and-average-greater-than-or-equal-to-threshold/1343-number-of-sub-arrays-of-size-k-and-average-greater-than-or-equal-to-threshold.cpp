class Solution {
public:
    int numOfSubarrays(vector<int>& arr, int k, int threshold) {
        int left= 0;

        double avg= 0;
        int ans= 0;
        for(int right=0;right<k;++right) {
            avg+= (double)arr[right]/k;
        }

        if(avg >= threshold) ans++;

        for(int right=k;right<arr.size();++right) {
            avg+= (double)arr[right]/k;

            avg-= (double)arr[left]/k;
            left++;

            if(avg >= threshold) ans++;
        }

        return ans;
    }
};

// class Solution {
// public:
//     int numOfSubarrays(vector<int>& arr, int k, int threshold) {
//         int left= 0;
//         int right= 0;

//         int sum= 0;
//         int count= 0;
//         int ans= 0;
//         for(int right= 0;right<arr.size();++right) {
//             sum+= arr[right];

//             if(right-left+1 > k) {
//                 sum-= arr[left];
//                 left++;
//             }

//             if(right-left+1 == k) {
//                 if(sum/k >= threshold) count++;
//             }

//             ans= max(ans, count);
//         }

//         return ans;
//     }
// };