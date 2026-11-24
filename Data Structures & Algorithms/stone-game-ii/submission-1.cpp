class Solution {
public:
    int stoneGameII(vector<int>& piles) {
        long long ans;
        int n = piles.size();

        // memo[start][m] 記錄從 start 開始、當前參數為 m 時的最大淨勝分
        vector<vector<int>> memo(n, vector<int>(n + 1, INT_MIN));

        auto dfs = [&](auto &self, int start, int m)->int{
            if(start >= n) return 0;
            if (memo[start][m] != INT_MIN) return memo[start][m];
            int res = INT_MIN;
            int sum = 0;
            int limit = min(2 * m, n - start);
            for(int i = 0 ; i < limit; i++){
                sum += piles[start + i];
                res = max(res, sum - self(self, start + i + 1, max(m, i + 1)));                
            }
            return memo[start][m] = res;
        };
      
        long long total = 0;
        for(int p : piles) total += p;
        ans = dfs(dfs, 0, 1);
        return (ans + total) / 2;
    }
};