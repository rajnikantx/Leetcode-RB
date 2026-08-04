class Solution {
public:
    string frequencySort(string s) {
        unordered_map<char, int> mp;

        for(int i=0;i<s.size();++i) {
            mp[s[i]]++;
        }

        vector<pair<int, char>> v;

        for(const auto& p:mp){
            v.push_back({p.second, p.first});
        }

        sort(v.rbegin(), v.rend());

        string ans="";
        for(int i=0;i<v.size();++i) {
            ans+=string(v[i].first, v[i].second);
        }

        return ans;
    }
};

// class Solution {
// public:
//     string frequencySort(string s) {
//         priority_queue<pair<int, char>> pq;
//         unordered_map<char, int> mp;

//         for(int i=0;i<s.size();++i) {
//             mp[s[i]]++;
//         }

//         for(const auto& p:mp) {
//             pq.push({p.second, p.first});
//         }

//         string ans= "";
//         while(!pq.empty()) {
//             auto temp= pq.top();
//             pq.pop();
//             ans+=string(temp.first, temp.second);
//         }

//         return ans;
//     }
// };