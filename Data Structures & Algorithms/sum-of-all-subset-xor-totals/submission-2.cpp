class Solution {
public:
    int subsetXORSum(const vector<int>& nums) {
        return dfs(nums, 0, 0);
    }

private:
    int dfs(const vector<int>& nums, int idx, int current_xor) {
        if (idx == static_cast<int>(nums.size())) {
            return current_xor;
        }
        int skip = dfs(nums, idx + 1, current_xor);
        int take = dfs(nums, idx + 1, current_xor ^ nums[idx]);
        return skip + take;
    }
};