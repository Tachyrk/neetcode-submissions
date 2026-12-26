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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        TreeNode* current = root;
        TreeNode* prev = nullptr;
        while(current){
            prev = current;
            if(current-> val > val){
                current = current->left;
            }else{
                current = current->right;
            }            
        }
        current = new TreeNode(val);
        if(!prev){
            return current;
        }
        if(val > prev->val) prev->right = current;
        else prev->left = current;

        return root;
    }
};