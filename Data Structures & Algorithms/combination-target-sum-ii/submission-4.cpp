class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        int n = candidates.size();
        sort(candidates.begin(), candidates.end());

        vector<vector<int>> ans;
        vector<int> temp;
        temp.reserve(n);

        auto dfs = [&](auto &self, int start, int sum)->void{
            if(sum == target){
                ans.push_back(temp);
                return;
            }
            for(int i = start; i < n; i++){
                if(i > start && candidates[i] == candidates[i - 1]) continue;
                if(sum + candidates[i] > target) break;
                temp.push_back(candidates[i]);
                self(self, i + 1, sum + candidates[i]);
                temp.pop_back();
            }
        };

        dfs(dfs, 0, 0);
        return ans;
    }
};
