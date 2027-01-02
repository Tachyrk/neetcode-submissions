class Solution {
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = nums.size();
        vector<int> temp;
        temp.reserve(n);

        sort(nums.begin(), nums.end());
        bitset<8> visited;
        auto dfs = [&](auto &self)->void{
            if(temp.size() == n){
                ans.push_back(temp);
                return;
            }

            for(int i = 0; i < n; i++){
                if(i > 0 && nums[i] == nums[i - 1] && !visited[i - 1]) continue;
                if(!visited[i]){
                    visited.set(i);
                    temp.push_back(nums[i]);
                    self(self);
                    temp.pop_back();
                    visited.reset(i);
                }
            }
        };

        dfs(dfs);
        return ans;
    }
};