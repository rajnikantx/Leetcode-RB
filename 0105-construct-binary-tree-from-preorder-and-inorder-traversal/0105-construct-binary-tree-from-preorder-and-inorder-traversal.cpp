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
class Solution {
    int idx=0;
    unordered_map<int, int> inorderMap;
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for(int i=0;i<inorder.size();++i) {
            inorderMap[inorder[i]]= i;
        }

        idx=0;

        return arrayToTree(preorder, 0, inorder.size()-1);
    }

    TreeNode* arrayToTree(vector<int>& preorder, int left, int right) {
        if(left>right) return nullptr;

        int rootVal= preorder[idx++];
        TreeNode* root= new TreeNode(rootVal);

        int mid= inorderMap[rootVal];

        root->left= arrayToTree(preorder, left, mid-1);
        root->right= arrayToTree(preorder, mid+1, right);

        return root;
    }
};