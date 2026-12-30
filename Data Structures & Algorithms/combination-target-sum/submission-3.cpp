class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        int n = nums.size();
        sort(nums.begin(), nums.end(), [](const int a, const int b){
            return a > b;
        });

        vector<vector<int>> ans;
        vector<int> temp;
        temp.reserve(n);
        int sum = 0;
        auto backtrack = [&](auto &self, int idx)->void{
            if(sum >= target){
                if(sum == target) ans.push_back(temp);
                return;
            }

            for(int i = idx; i < n; i++){
                if(sum + nums[i] > target) continue;
                temp.push_back(nums[i]);
                sum += nums[i];
                self(self, i);
                temp.pop_back();
                sum -= nums[i];
            }
        };

        backtrack(backtrack, 0);

        return ans;
    }
};
