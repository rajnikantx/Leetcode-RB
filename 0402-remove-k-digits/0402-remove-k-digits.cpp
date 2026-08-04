class Solution {
public:
    string removeKdigits(string num, int k) {
        int n = num.size();
        stack<char> s; // Changed to stack<char>

        for (int i = 0; i < n; ++i) {
            // Compare s.top() directly with num[i]
            while (!s.empty() && s.top() > num[i] && k > 0) {
                s.pop();
                k--;
            }
            s.push(num[i]);
        }

        // 1. Pop remaining elements if k > 0
        while (!s.empty() && k > 0) {
            s.pop();
            k--;
        }

        string ans = "";

        // 2. Build string using s.top() instead of s.back()
        while (!s.empty()) {
            ans += s.top();
            s.pop();
        }

        // 3. Reverse ans (since stack pops in reverse order)
        reverse(ans.begin(), ans.end());

        // 4. Remove LEADING zeros
        int start = 0;
        while (start < ans.size() && ans[start] == '0') {
            start++;
        }
        ans = ans.substr(start);

        // Return "0" if string is empty
        return ans.empty() ? "0" : ans;
    }
};