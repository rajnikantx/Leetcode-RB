#include <string>
#include <stack>

class Solution {
public:
    int scoreOfParentheses(string s) {
        int n = s.size();
        stack<int> st;
        int score = 0;

        for (int i = 0; i < n; ++i) {
            if (s[i] == '(') {
                st.push(i);
            } else {
                int pushidx = st.top();
                st.pop();

                if (pushidx + 1 == i) {
                    score += (1 << st.size()); // 2^(remaining open brackets)
                }
            }
        }

        return score;
    }
};