class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> ans;
        string temp = "";
        
        int total_size = n << 1;
        auto dfs = [&](auto &self, int left_cnt, int right_cnt)->void{
            if(temp.size() == total_size){
                ans.push_back(temp);
                return;
            }
            if(left_cnt < n){
                temp.push_back('(');
                self(self, left_cnt + 1, right_cnt);
                temp.pop_back();
            }
            if(left_cnt > right_cnt){
                temp.push_back(')');
                self(self, left_cnt, right_cnt + 1);
                temp.pop_back();
            }
        };

        dfs(dfs, 0, 0);
        return ans;
    }
};
