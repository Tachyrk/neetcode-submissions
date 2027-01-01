class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        vector<int> temp;
        temp.reserve(n);

        sort(nums.begin(), nums.end());
        auto backtrack = [&](auto &self, int start, bool choose)->void{            
            if(start >= n){
                ans.push_back(temp);
                return;
            }
            self(self, start + 1, false);
            if(start > 0 && nums[start] == nums[start - 1] && !choose){
                // Cannot choose
            }else{
                temp.push_back(nums[start]);
                self(self, start + 1, true);
                temp.pop_back();
            }
            
        };

        backtrack(backtrack, 0, true);

        return ans;
    }
};
