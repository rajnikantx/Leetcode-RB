class Solution {
public:
    int maxFreq(string s, int maxLetters, int minSize, int maxSize) {
        int n= s.size();

        int left= 0;
        unordered_map<string, int> mp;
        vector<int> unique(26, 0);
        int ans=0;
        int count= 0;
        for(int right=0;right<n;++right) {
            unique[s[right] - 'a']++;
            
            if(unique[s[right] - 'a'] == 1) {
                count++;
            }
            while(right-left+1 > minSize) {
                unique[s[left] - 'a']--;
                if(unique[s[left] - 'a'] == 0) count--;

                left++;
            }
            
            if(right-left+1>=minSize && right-left+1<=maxSize && count<= maxLetters) {
                string subString= s.substr(left, right-left+1);
                mp[subString]++;
                ans= max(ans, mp[subString]);
            }
        }

        return ans;
    }
};