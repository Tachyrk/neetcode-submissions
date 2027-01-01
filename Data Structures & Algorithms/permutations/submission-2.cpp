class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> ans;
        vector<int> temp;
        temp.reserve(n);

        bitset<6> visited;
        visited.reset();

        auto dfs = [&](auto &self)->void{
            if(temp.size() == n){
                ans.push_back(temp);
                return;
            }

            for(int i = 0; i < n; i++){
                if(!visited[i]){
                    visited.set(i);
                    temp.push_back(nums[i]);
                    self(self);
                    visited.reset(i);
                    temp.pop_back();
                }
            }
        };

        dfs(dfs);

        return ans;
    }
};
