// class Solution {
// // APPROACH 1: iterating
// public:
//     int numberOfPoints(vector<vector<int>>& nums) {
//         int n = nums.size();
//         sort(nums.begin(), nums.end());

//         int last_coordinate = 0;
//         int intersection = 0;
        
//         for(int i = 0; i < n; ++i) {
//             int start = nums[i][0];
//             int end = nums[i][1];

//             // FIX 1: Changed >= to > to prevent double-counting when start == last_coordinate
//             if(start > last_coordinate) { 
//                 intersection += end - start + 1; // include start
//                 last_coordinate = end;
//             } 
//             // FIX 2: Changed < to <= to correctly handle partial overlaps
//             else if(start <= last_coordinate && end > last_coordinate) { 
//                 intersection += end - last_coordinate; // exclude start
//                 last_coordinate = end;
//             }
//         }

//         return intersection;
//     }
// };




class Solution {
// APPROACH 2: Difference Array
public:
    int numberOfPoints(vector<vector<int>>& nums) {
        int n= nums.size();
        vector<int> coordinates(102, 0);

        for(int i=0;i<n;++i) {
            int start= nums[i][0];
            int end= nums[i][1];

            coordinates[start]+= 1;
            coordinates[end+1]-= 1; // include end
        }

        int intersection= 0;
        int curr_cars= 0;
        for(int i=1;i<=100;++i) {
            curr_cars+=coordinates[i];
            if(curr_cars>0) {
                intersection++;
            }
        }

        return intersection;
    }
};