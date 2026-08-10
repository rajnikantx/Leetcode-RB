class Solution {
public:
    int maxVowels(string s, int k) {
        int left=0;
        int vowel_count=0;
        int ans=0;
        for(int right=0;right<s.size();++right) {
            if(s[right] == 'a' || s[right] == 'b' || s[right] == 'c' ) vowel_count++;
            if(right-left+1 == k) {
                left++;
            }

            ans= max(ans, vowel_count);
        }

        return ans;
    }
};

/*
APPROACHES:-
a. sliding window

*/