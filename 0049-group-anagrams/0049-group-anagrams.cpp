/*
IMPLEMENTATION LOGIC:-
we are asked to keep the words that can be rearrange in same to put in same vector.
we can check this , by counting the frequency of all letter and if frequence of all letter is same then they can be put in the same buckets
or, we can arrange each word and if same then put those into same buckets
*/
/*
APPROACHES:-
a. hashmap -> i try to count the frequency of letter and store in a vector or map, but rather than that , TRICK was to store in a string
b. sorting -> again use hashmap to count the frequency of sorted word, it reduct the work to convert to string 
*/


class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> freq_count;

        for(string s: strs) {
            vector<int> v(26,0);
            for(int c: s) {
                v[c-'a']++;
            }

            string key= "";
            for(int i=0;i<v.size();++i) {
                key += to_string(i) + "#" + to_string(v[i]) + "#"; 
            }

            freq_count[key].push_back(s);
        }

        vector<vector<string>> ans;
        for(auto [key, value]: freq_count) {
            ans.push_back(value);
        }

        return ans;
    }
};


