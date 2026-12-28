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
    int maxPathSum(TreeNode* root) {
        int ans = INT_MIN;
        auto dfs = [&](auto &self, TreeNode* node)->int{
            if(!node) return 0;
            int left_val = max(self(self, node->left), 0);
            int right_val = max(self(self, node->right), 0); 
            ans = max(left_val + right_val + node->val, ans);
            return max(left_val, right_val) + node->val;
        };

        dfs(dfs, root);
        return ans;
    }
};
