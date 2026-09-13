class Solution {
public:
    TreeNode* searchBST(TreeNode* root, int val) {
        if(root == nullptr) return nullptr;
        if(root->val == val) return root;

        if(val<root->val) {
            return searchBST(root->left, val);
        }
        return searchBST(root->right, val);
    }
};


// class Solution {
// public:
//     TreeNode* searchBST(TreeNode* root, int val) {
//         if(root==nullptr) return nullptr;
//         if(root->val== val) return root;

//         TreeNode* leftRoot= searchBST(root->left, val);
//         if(leftRoot != nullptr) {
//             return leftRoot;
//         }

//         return searchBST(root->right, val);
//     }
// };