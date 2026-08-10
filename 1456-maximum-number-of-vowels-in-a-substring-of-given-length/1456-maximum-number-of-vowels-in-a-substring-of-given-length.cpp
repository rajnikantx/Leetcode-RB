class Solution {
public:
    int maxVowels(string s, int k) {
        int left=0;
        int vowel_count=0;
        int ans=0;

        for(int right=0;right<s.size();++right) {
            if(s[right] == 'a' || s[right] == 'e' || s[right] == 'i' || s[right] == 'o' || s[right] == 'u') {
                vowel_count++;
            }

            if(right-left+1 > k) {
                if(s[left] == 'a' || s[left] == 'e' || s[left] == 'i' || s[left] == 'o' || s[left] == 'u') {
                    vowel_count--;
                }
                left++;
            }

            ans= max(ans, vowel_count);
        }

        return ans;
    }
};

/*
APPROACHES:-
a. sliding window: T=O(n) , S=O(1)
b. 2 pointer: sliding windown works on the principle of 2 pointers

*/

/*
a. can also be solved using == instead of >, 
*/