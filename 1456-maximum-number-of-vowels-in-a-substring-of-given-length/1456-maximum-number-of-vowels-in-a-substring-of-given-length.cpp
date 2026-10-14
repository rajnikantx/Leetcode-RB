class Solution {
public:
    bool isVowel(char ch) {
        if(ch=='a' || ch=='e' || ch=='i' || ch=='o' || ch=='u') return true;
        return false;
    }

    int maxVowels(string s, int k) {
        int left= 0;
        int right= 0;

        int vowel_count= 0;
        int ans= 0;

        for(int right=0;right<s.size();++right) {
            if(isVowel(s[right])) {
                vowel_count++;
            }
            
            if(right-left+1 > k) {
                if(isVowel(s[left])) vowel_count--;
                left++;
            }

            ans= max(ans, vowel_count);
        }

        return ans;
    }
};


// class Solution {
// public:
//     bool isVowel(char c) {
//         if(c=='a' || c=='e' || c=='i' || c=='o' || c=='u') return true;
//         return false;
//     }

//     int maxVowels(string s, int k) {
//         int n= s.size();
//         int left= 0;
//         int right= 0;

//         int ans= 0;
//         int vowel_count= 0;
//         for(int right=0;right<n;++right) {
//             if(right-left+1 <= k) {
//                 if(isVowel(s[right])) {
//                     vowel_count++;
//                 }
//             }else {
//                 if(isVowel(s[right])) {
//                     vowel_count++;
//                 }
//                 if(isVowel(s[left])) {
//                     vowel_count--;
//                 }
//                 left++;
//             }

//             ans= max(ans, vowel_count);
//         }

//         return ans;
//     }
// };