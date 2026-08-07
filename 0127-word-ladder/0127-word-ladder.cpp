class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        int n= beginWord.size();

        unordered_set<string> st(wordList.begin(), wordList.end());
        if(!st.count(endWord)) return 0;

        queue<pair<string, int>> q;
        q.push({beginWord, 1});

        while(!q.empty()) {
            auto [word, distance]= q.front();
            q.pop();
            if(word==endWord) return distance;

            for(int i=0;i<word.size();++i) {
                char originalchar= word[i];
                for(char c='a';c<='z';++c) {
                    word[i]=c;
                    if(st.count(word)) {
                        q.push({word, distance+1});
                        st.erase(word);
                    }
                }
                word[i]= originalchar; // When you don't reset it, that changed character stays there and ruins the word when the outer loop moves on to test the next character position.
            }
        }

        return 0;
    }
};



// APPROACHES:
// put all the word from wordlist, beginword and endword in a custom heap lexographically, then start counting from beginwword to endword -> its wrong as question is asking for smallest connectivity with only one letter change at a time from previous, while this method has nothing to do with that.

// for checking condition, we can 1. consider wordlist as the neighbour and before chosing one, check that it has only one letter different 2. change the character and then check whether udpated word exist in wordlist or not.