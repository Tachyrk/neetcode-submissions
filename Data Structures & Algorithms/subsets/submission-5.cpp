class Solution {
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        vector<int> temp;
        temp.reserve(n);

        auto backtrack = [&](auto &self, int start)->void{
            if(start == n){
                ans.push_back(temp);
                return;
            }

            self(self, start + 1);
            temp.push_back(nums[start]);
            self(self, start + 1);
            temp.pop_back();
        };

        backtrack(backtrack, 0);

        return ans;
    }
};
