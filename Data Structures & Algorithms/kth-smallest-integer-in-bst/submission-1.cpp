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
    int kthSmallest(TreeNode* root, int k) {
        int cnt = 0;
        TreeNode* current = root;
        stack<TreeNode*> st;
        
        while(current || !st.empty()){
            while(current){
                st.push(current);
                current = current->left;
            }

            TreeNode* node = st.top();
            st.pop();
            cnt++;
            if(cnt == k) return node->val;
            if(node->right){
                current = node->right;
            }
        }
        return 0;        
    }
};
