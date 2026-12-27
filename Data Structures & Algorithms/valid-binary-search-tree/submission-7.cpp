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
public:
    bool isValidBST(TreeNode* root) {
        if(!root) return true;
        TreeNode* current = root;
        TreeNode* prev = nullptr;
        stack<TreeNode*> st;
        while(current || !st.empty()){
            while(current){
                st.push(current);
                current = current->left;
            }
            TreeNode* node = st.top();
            st.pop();
            if(prev && node->val <= prev->val) return false;
            prev = node;
            if(node->right){
                current = node->right;
            }
        }
        return true;
    }
};
