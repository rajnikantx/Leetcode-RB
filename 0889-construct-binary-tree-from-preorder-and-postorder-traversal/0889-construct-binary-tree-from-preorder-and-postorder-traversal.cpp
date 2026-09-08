class Solution {
private:
    int preIndex = 0;
    int postIndex = 0;

public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        // 1. Create a node from the current front of preorder
        TreeNode* root = new TreeNode(preorder[preIndex++]);
        
        // 2. If this node's value matches the front of postorder,
        // it means this node is a leaf (it has no children).
        if (root->val != postorder[postIndex]) {
            // If it doesn't match, it has a left child!
            root->left = constructFromPrePost(preorder, postorder);
        }
        
        // 3. Check again. If it still doesn't match postorder,
        // it means it also has a right child!
        if (root->val != postorder[postIndex]) {
            root->right = constructFromPrePost(preorder, postorder);
        }
        
        // 4. Once both children are done, this root is fully complete.
        // We move the postIndex forward because we are done with this root.
        postIndex++;
        
        return root;
    }
};
