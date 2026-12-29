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
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        int n = preorder.size();
        unordered_map<int, int> get_pos(n);
        for(int i = 0; i < n; i++){
            get_pos[inorder[i]] = i;
        }

        auto dfs = [&](auto &self, int idx, int start, int end)->TreeNode*{
            if(start > end) return nullptr;
            
             TreeNode *node = new TreeNode(preorder[idx]);
             int pos = get_pos[preorder[idx]];         

             int left_cnt = pos - start;   
             node->left = self(self, idx + 1, start, pos - 1);
             node->right = self(self, left_cnt + idx + 1, pos + 1, end);
             return node;
        };

        return dfs(dfs, 0, 0, n - 1);
    }
};
