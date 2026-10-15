class Solution {
public:
    int maxFreq(string s, int maxLetters, int minSize, int maxSize) {
        int n= s.size();

        int left= 0;
        unordered_map<string, int> mp;
        unordered_map<char, int> unique;
        int ans=0;

        for(int right=0;right<n;++right) {
            unique[s[right]]++;

            while(right-left+1 > minSize) {
                unique[s[left]]--;
                if(unique[s[left]] == 0) unique.erase(s[left]);

                left++;
            }
            
            if(right-left+1>=minSize && right-left+1<=maxSize && unique.size()<= maxLetters) {
                string subString= s.substr(left, right-left+1);
                mp[subString]++;
                ans= max(ans, mp[subString]);
            }
        }

        return ans;
    }
};