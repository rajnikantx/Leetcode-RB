class Solution {
public:
    int candy(vector<int>& ratings) {
        int n= ratings.size();
        vector<int> candies(n, 1);

        for(int i=1;i<n;++i) {
            if(ratings[i]>ratings[i-1]) candies[i]= candies[i-1]+1;
        }

        int total_candies=candies[n-1];
        for(int i=n-2;i>=0;--i) {
            if(ratings[i]>ratings[i+1]) candies[i]= max(candies[i], candies[i+1]+1);
            total_candies+=candies[i];
        }

        return total_candies;
    }
};


// class Solution {
// public:
//     int candy(vector<int>& ratings) {
//         int n = ratings.size();
//         if (n == 0) return 0;
        
//         vector<int> candies(n, 1);

//         // Pass 1: Left to Right (Check left neighbor)
//         for (int i = 1; i < n; ++i) {
//             if (ratings[i] > ratings[i-1]) {
//                 candies[i] = candies[i-1] + 1; // Take left neighbor's candy + 1
//             }
//         }

//         // Pass 2: Right to Left (Check right neighbor)
//         int total_candies = candies[n-1]; // Start tracking total with the last element
//         for (int i = n - 2; i >= 0; --i) {
//             if (ratings[i] > ratings[i+1]) {
//                 // Must be greater than right neighbor, but don't ruin Left Pass work!
//                 candies[i] = max(candies[i], candies[i+1] + 1);
//             }
//             total_candies += candies[i]; // Add to total safely
//         }

//         return total_candies;
//     }
// };
