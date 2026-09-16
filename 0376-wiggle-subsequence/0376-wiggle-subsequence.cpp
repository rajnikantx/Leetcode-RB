#include <vector>
#include <algorithm>

class Solution {
public:
    int wiggleMaxLength(std::vector<int>& nums) {
        if (nums.empty()) return 0;
        
        // Start both options at 1, because a single number is a valid sequence
        int up = 1;
        int down = 1;
        
        for (size_t i = 1; i < nums.size(); ++i) {
            // If the current number goes UP, it builds on the best previous DOWN sequence
            if (nums[i] > nums[i - 1]) {
                up = down + 1;
            }
            // If the current number goes DOWN, it builds on the best previous UP sequence
            else if (nums[i] < nums[i - 1]) {
                down = up + 1;
            }
        }
        
        // The answer is the maximum length achieved from either direction
        return std::max(up, down);
    }
};
