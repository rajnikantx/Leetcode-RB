#include <string>
#include <stack>
#include <algorithm>

class Solution {
public:
    int longestValidParentheses(string s) {
        stack<int> st;
        st.push(0); // Base level score
        int maxLen = 0;

        for (char c : s) {
            if (c == '(') {
                st.push(0); // Open new nesting level
            } else {
                if (st.size() > 1) {
                    int inner = st.top();
                    st.pop();

                    // Directly add +2 for the current matched pair
                    st.top() += inner + 2;
                    maxLen = max(maxLen, st.top());
                } else {
                    // Unmatched ')', reset current level length to 0
                    st.top() = 0;
                }
            }
        }

        return maxLen;
    }
};