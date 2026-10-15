class Solution {
public:
    int maxFreq(string s, int maxLetters, int minSize, int maxSize) {
        int n = s.size();

        int left = 0;
        unordered_map<string, int> mp;
        unordered_map<char, int> unique;
        int ans = 0;

        for (int right = 0; right < n; ++right) {
            // Add the current character at 'right' to the window
            unique[s[right]]++;

            // Shrink the window from the left if it exceeds minSize
            while (right - left + 1 > minSize) {
                unique[s[left]]--;
                if (unique[s[left]] == 0) {
                    unique.erase(s[left]);
                }
                left++;
            }
            
            // Once the window size is exactly minSize, check the unique letters constraint
            if (right - left + 1 == minSize) {
                if (unique.size() <= maxLetters) {
                    string subString = s.substr(left, right - left + 1);
                    mp[subString]++;
                    ans = max(ans, mp[subString]);
                }
            }
        }
        
        return ans;
    }
};