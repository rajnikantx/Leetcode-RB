class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();

        unordered_map<string, vector<string>> arranged;
        vector<vector<string>> ans;

        for(int i = 0; i < n; ++i) {
            string word = strs[i];

            unordered_map<char, int> mp;

            for(char ch: word) {
                mp[ch]++;
            }

            string key = "";
            for(char ch = 'a'; ch <= 'z'; ++ch) {
                if(mp.count(ch)) {
                    key += ch;
                    key += to_string(mp[ch]);
                    key += '#';
                }
            }

            arranged[key].push_back(strs[i]);
        }

        for(auto& [key, value]: arranged) {
            ans.push_back(value);
        }

        return ans;
    }
};