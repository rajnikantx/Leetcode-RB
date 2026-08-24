/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */


// class Solution {
// public:
//     vector<int> preorderTraversal(TreeNode* root) {
//         if(root == nullptr) return {};
//         vector<int> ans;
//         ans.push_back(root->val);
//         vector<int> left= preorderTraversal(root->left);
//         vector<int> right= preorderTraversal(root->right);

//         ans.insert(ans.end(), left.begin(), left.end());
//         ans.insert(ans.end(), right.begin(), right.end());

//         return ans;
//     }
// };


class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> ans;
        traverse(root, ans);
        return ans;
    }

private:
    void traverse(TreeNode* root, vector<int>& ans) {
        // Base case: stop if node is null
        if (root == nullptr) return; 
        
        // 1. Visit Root
        ans.push_back(root->val);    
        
        // 2. Visit Left Subtree
        traverse(root->left, ans);   
        
        // 3. Visit Right Subtree
        traverse(root->right, ans);  
    }
};
