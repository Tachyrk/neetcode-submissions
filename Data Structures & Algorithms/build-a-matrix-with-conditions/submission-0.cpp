class Solution {
public:
    vector<vector<int>> buildMatrix(int k, vector<vector<int>>& rowConditions, vector<vector<int>>& colConditions) {
        int n = rowConditions.size();
        vector<int> row_indegree(k + 1, 0);
        vector<vector<int>> row_neighbors(k + 1);
        for(auto &rowC : rowConditions){
            int u = rowC[0];
            int v = rowC[1];
            row_neighbors[u].push_back(v);
            row_indegree[v]++;
        }

        vector<int> row_order(k + 1, 0);
        queue<int> q;
        int remain_cnt = k;
        for(int i = 1; i <= k; i++){
            if(row_indegree[i] == 0){
                q.push(i);
                remain_cnt--;
            }
        }
        int idx = 0;
        while(!q.empty()){
            int n = q.size();            
            while(n--){
                int node = q.front();
                row_order[node] = idx;
                q.pop();
                for(int next_node : row_neighbors[node]){               
                    if(--row_indegree[next_node] == 0){
                        q.push(next_node);
                        remain_cnt--;
                    }
                }
            }
            
            idx++;
        }

        if(remain_cnt != 0) return {};

        //Cal col-------------------------------------------------------
        int m = colConditions.size();
        vector<int> col_indegree(k + 1, 0);
        vector<vector<int>> col_neighbors(k + 1);

        for(auto &colC : colConditions){
            int u = colC[0];
            int v = colC[1];
            col_neighbors[u].push_back(v);
            col_indegree[v]++;
        }

        vector<int> col_order(k + 1, 0);
        q = queue<int>();
        remain_cnt = k;

        for(int i = 1; i <= k; i++){
            if(col_indegree[i] == 0){
                q.push(i);
                remain_cnt--;
            }
        }
        idx = 0;
        while(!q.empty()){
            int n = q.size();            
            while(n--){
                int node = q.front();
                col_order[node] = idx;
                q.pop();
                for(int next_node : col_neighbors[node]){               
                    if(--col_indegree[next_node] == 0){
                        q.push(next_node);
                        remain_cnt--;
                    }
                }
            }            
            idx++;
        }

        if(remain_cnt != 0) return {};

        vector<int> sorted_idx(k);
        iota(sorted_idx.begin(), sorted_idx.end(), 1);
        sort(sorted_idx.begin(), sorted_idx.end(), [&](const int a, const int b){
            return row_order[a] < row_order[b];
        });

        vector<int> row_idx(k + 1);
        for(int i = 0; i < k; i++){
            int idx = sorted_idx[i];
            row_idx[idx] = i;
        }

        sort(sorted_idx.begin(), sorted_idx.end(), [&](const int a, const int b){
            return col_order[a] < col_order[b];
        });

        vector<int> col_idx(k + 1);
        for(int i = 0; i < k; i++){
            int idx = sorted_idx[i];
            col_idx[idx] = i;
        }

        vector<vector<int>> ans(k, vector<int>(k, 0));
        for(int i = 1; i <= k; i++){
            ans[row_idx[i]][col_idx[i]] = i;
        }

        return ans;
    }
};