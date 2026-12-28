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
    int rob(TreeNode* root) {
        //{rob this node, not rob this node}
        auto dfs = [&](auto &self, TreeNode* node)->pair<int, int>{
            if(!node) return {0, 0};
            auto [rob_left, skip_left] = self(self, node->left);
            auto [rob_right, skip_right] = self(self, node->right);
            return {skip_left + skip_right + node->val, max(rob_left, skip_left) + max(rob_right, skip_right)};
        };

        auto [rob_root, skip_root] = dfs(dfs, root);
        return max(rob_root, skip_root);
    }
};