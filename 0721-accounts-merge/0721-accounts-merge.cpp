#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <unordered_map>

using namespace std;

class DSU {
    vector<int> parent, size;
public:
    DSU(int n) {
        parent.resize(n);
        size.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int i) {
        if(parent[i] == i) return i;
        return parent[i]=find(parent[i]);
    }

    // FIX 1: Changed return type from 'int' to 'bool' to match return statements
    bool unite(int i, int j) {
        int root_i= find(i);
        int root_j= find(j);

        if(root_i == root_j) return false;

        if(size[root_i] < size[root_j]) {
            swap(root_i, root_j);
        }

        parent[root_j]= root_i;
        size[root_i]+= size[root_j];

        return true;
    }

    bool connected(int i, int j) {
        return find(i) == find(j);
    }

    int getSize(int i) {
        return size[find(i)];
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n= accounts.size();
        unordered_map<string, int> emailToId;
        unordered_map<string, string> emailToName; // you can use id to email, instead of email to name
        int emailCount=0;

        for(int i=0;i<accounts.size();++i) {
            for(int j=1;j<accounts[i].size();++j) {
                if(!emailToId.count(accounts[i][j])) {
                    emailToName[accounts[i][j]]= accounts[i][0];
                    emailToId[accounts[i][j]]= emailCount;
                    emailCount++;
                }

            }
        }

        DSU dsu(emailCount);

        for(int i=0;i<n;++i) {
            int primary_email= emailToId[accounts[i][1]];
            for(int j=2;j<accounts[i].size();++j) {
                // FIX 2: Fixed typo 'account[i][j]' -> 'accounts[i][j]'
                int linked_email= emailToId[accounts[i][j]];
                dsu.unite(primary_email, linked_email);
            }
        }

        // unordered_map<string, vector<string>> groups; // grouping by name would accidenly merge two completely separate people named same
        // for(int i=0;i<emailCount;++i) { // to get email from id , we need another map to fetch email from that id
        //     int roodId= dsu.find(i);
        //     ans[accountName].push_back(emailToName[i]);
        // }

        unordered_map<int, vector<string>> groups;
        // FIX 3: Fixed structured binding syntax by adding missing opening bracket '[' -> auto& [email, id]
        for(auto& [email, id]: emailToId) {
            int root= dsu.find(id);
            groups[root].push_back(email);
        }

        vector<vector<string>> ans;
        // FIX 4: Fixed structured binding syntax by adding missing opening bracket '[' -> auto& [root, emails]
        for(auto& [root, emails]: groups) {
            sort(emails.begin(), emails.end());

            vector<string> temp;
            temp.push_back(emailToName[emails[0]]);
            for(string& email:emails) {
                temp.push_back(email);
            }

            ans.push_back(temp);
        }

        return ans;
    }
};