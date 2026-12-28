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
    TreeNode* removeLeafNodes(TreeNode* root, int target) {
        if(!root) return nullptr;
        bool root_deleted = false;

        auto dfs = [&](auto &self, TreeNode* node, TreeNode* parent)->void{
            if(!node) return;
            self(self, node->left, node);
            self(self, node->right, node);

            if(node->val == target){
                if(!node->left && !node->right){
                    if(parent){
                        if(parent->left == node) parent->left = nullptr;
                        else parent->right = nullptr;
                    }else{
                        root_deleted = true;
                    }
                    delete node;
                }
            }
            return;
        };

        dfs(dfs, root, nullptr);
        
        return root_deleted ? nullptr : root;
    }
};