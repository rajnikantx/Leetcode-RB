class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<vector<int>> ans;
        int n1 = nums1.size();
        int n2 = nums2.size();
        
        // Min-heap stores: {sum, {index1, index2}}
        priority_queue<pair<int, pair<int, int>>, 
                       vector<pair<int, pair<int, int>>>, 
                       greater<pair<int, pair<int, int>>>> pq;
        
        // Push initial elements: nums1[0] paired with nums2 elements up to k
        for (int j = 0; j < min(n2, k); ++j) {
            pq.push({nums1[0] + nums2[j], {0, j}});
        }
        
        // Extract the smallest pairs k times
        while (k-- > 0 && !pq.empty()) {
            auto top = pq.top();
            pq.pop();
            
            int i = top.second.first;
            int j = top.second.second;
            
            ans.push_back({nums1[i], nums2[j]});
            
            // If there is a next element in nums1, push the new pair
            if (i + 1 < n1) {
                pq.push({nums1[i + 1] + nums2[j], {i + 1, j}});
            }
        }
        
        return ans;
    }
};
