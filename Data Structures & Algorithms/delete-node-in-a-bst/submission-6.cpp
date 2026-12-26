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
    TreeNode* deleteNode(TreeNode* root, int key) {
        if(!root) return root;
        TreeNode* current = root, *prev = nullptr;
        while(current){
            if(current->val == key) break;
            prev = current;
            if(current->val > key) current = current->left;
            else current = current->right;
        }

        if(!current) return root; // Not found;

        if(!current->left || !current->right){
            TreeNode* child = (current->left) ? current->left : current->right;
            if(!prev){
                delete current;
                return child;
            }
            if(prev->left == current) prev->left = child;
            else prev->right = child;
            delete current;
            return root;
        }


        // 2 個子節點：找右子樹最小值（中序後繼）
        TreeNode* target = current;
        prev = current;
        current = current->right;
        while (current->left) {
            prev = current;
            current = current->left;
        }

        target->val = current->val;
        TreeNode* child = current->right; // 後繼保證沒有左子樹
        if (prev->left == current) prev->left = child;
        else prev->right = child;
        //prev->left = child;

        delete current;
        return root;
    }
};