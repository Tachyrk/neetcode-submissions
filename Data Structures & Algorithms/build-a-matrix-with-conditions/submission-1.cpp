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

        vector<int> row_idx(k + 1);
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
            int node = q.front();                
            row_idx[node] = idx++;
            q.pop();
            for(int next_node : row_neighbors[node]){               
                if(--row_indegree[next_node] == 0){
                    q.push(next_node);
                    remain_cnt--;
                }
            }  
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

        vector<int> col_idx(k + 1);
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
            int node = q.front();   
            col_idx[node] = idx++;         
            q.pop();
            for(int next_node : col_neighbors[node]){               
                if(--col_indegree[next_node] == 0){
                    q.push(next_node);
                    remain_cnt--;
                }
            }            
        }

        if(remain_cnt != 0) return {};
        

        vector<vector<int>> ans(k, vector<int>(k, 0));
        for(int i = 1; i <= k; i++){
            ans[row_idx[i]][col_idx[i]] = i;
        }

        return ans;
    }
};