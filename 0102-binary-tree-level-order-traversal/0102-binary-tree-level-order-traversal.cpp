
// class Solution {
// public:
//     vector<vector<int>> levelOrder(TreeNode* root) {
//         if(!root) return {};
//         queue<pair<TreeNode*, int>> q;
//         q.push({root, 0});

//         // unordered_map<int, vector<int>> mp;
//         vector<vector<int>> ans;

//         while(!q.empty()) {
//             auto [node, depth]= q.front();
//             q.pop();
//             // mp[depth].push_back(node);
//             if(depth == ans.size()) ans.push_back({});
//             ans[depth].push_back(node->val);

//             if(node->left) q.push({node->left, depth+1});
//             if(node->right) q.push({node->right, depth+1});
//         }

//         return ans;
//     }
// };

class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        if (!root) return {};

        vector<vector<int>> ans;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            int levelSize = q.size(); // Number of nodes at the current level
            vector<int> currentLevel;

            for (int i = 0; i < levelSize; ++i) {
                TreeNode* node = q.front();
                q.pop();

                currentLevel.push_back(node->val);

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }

            ans.push_back(currentLevel);
        }

        return ans;
    }
};