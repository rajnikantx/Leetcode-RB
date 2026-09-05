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
//     bool isBalanced(TreeNode* root) {
//         if(root==nullptr) return 0;

//         int leftTree= 1 + isBalanced(root->left); // MISMATCH RETURN TYPE
//         int rightTree= 1 + isBalanced(root->right); // MISMATCH RETURN TYPE

//         if(abs(leftTree-rightTree) <= 1) return true;
//         return false;

//         // MISSED THE SUMMING OF LEFT AND RIGHT TO A NODE
//     }
// };


class Solution {
public:
    int getHeight(TreeNode* root) {
        if(root==nullptr) return 0;
        
        int leftTree= 1+ getHeight(root->left);
        int rightTree= 1+ getHeight(root->right);

        return max(leftTree, rightTree);
    }

    bool isBalanced(TreeNode* root) {
        if(root==nullptr) return true;
        
        int left= getHeight(root->left);
        int right= getHeight(root->right);
        
        if(abs(left-right) >1) return false;
        return isBalanced(root->left) && isBalanced(root->right);
    }
};