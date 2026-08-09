class Solution {
public:
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        int n = price.size();
        
        // Multiplier array to encode/decode base-11 states
        vector<int> multiplier(n, 1);
        for (int i = 1; i < n; ++i) {
            multiplier[i] = multiplier[i - 1] * 11;
        }
        
        // Total states needed to reach target needs
        int targetState = 0;
        for (int i = 0; i < n; ++i) {
            targetState += needs[i] * multiplier[i];
        }
        
        // dp[state] stores the minimum cost to fulfill that exact combination of needs
        vector<int> dp(targetState + 1, 0);
        
        // Step 1: Initialize DP table with direct individual item purchases
        for (int state = 0; state <= targetState; ++state) {
            int current_state = state;
            int cost = 0;
            bool isValidState = true;
            
            for (int i = 0; i < n; ++i) {
                int count = current_state % 11;
                current_state /= 11;
                
                // If a sub-state requires more items than the total target needs, it's invalid
                if (count > needs[i]) {
                    isValidState = false;
                    break;
                }
                cost += count * price[i];
            }
            dp[state] = isValidState ? cost : 1e9; // 1e9 acts as infinity
        }
        
        // Step 2: Tabulate from state 0 up to target state
        for (int state = 0; state <= targetState; ++state) {
            if (dp[state] == 1e9) continue;
            
            // Try applying each special offer to the current state
            for (const auto& offer : special) {
                int nextState = state;
                bool isValidOffer = true;
                int current_state = state;
                
                for (int i = 0; i < n; ++i) {
                    int count = current_state % 11;
                    current_state /= 11;
                    
                    // Cannot buy more than what is targeted
                    if (count + offer[i] > needs[i]) {
                        isValidOffer = false;
                        break;
                    }
                    nextState += offer[i] * multiplier[i];
                }
                
                // Transition: Update the minimum cost for the next state
                if (isValidOffer && nextState <= targetState) {
                    dp[nextState] = min(dp[nextState], dp[state] + offer[n]);
                }
            }
        }
        
        return dp[targetState];
    }
};
