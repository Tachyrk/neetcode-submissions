class Solution {
public:
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        int m = edges.size();
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        vector<int> sorted_idx(m);
        iota(sorted_idx.begin(), sorted_idx.end(), 0);

        auto find = [&](auto &self, int a)->int{
            if(parent[a] != a){
                parent[a] = self(self, parent[a]);
            }
            return parent[a];
        };

        auto unite = [&](int a, int b)->void{
            int roota = find(find, a);
            int rootb = find(find, b);
            if(roota != rootb){
                parent[roota] = rootb;
            }
            return;
        };

        sort(sorted_idx.begin(), sorted_idx.end(), [&](const auto &a, const auto &b){
            return edges[a][2] < edges[b][2];
        });

        int min_total_weight = 0;
        for(int i = 0; i < m; i++){
            int idx = sorted_idx[i];
            int u = edges[idx][0];
            int v = edges[idx][1];
            int w = edges[idx][2];

            if(find(find, u) != find(find, v)){
                min_total_weight += w;
                unite(u, v);
            }
        }
       
        bitset<100> critical_edges;        
        vector<vector<int>> ans(2);
        
        for(int i = 0; i < m; i++){
            int remain_node = n;
            int temp_w = 0;
            //skip edge
            iota(parent.begin(), parent.end(), 0);
            for(int j = 0; j < m; j++){
                if(i == j) continue;

                int idx = sorted_idx[j];
                int u = edges[idx][0];
                int v = edges[idx][1];
                int w = edges[idx][2];

                if(find(find, u) != find(find, v)){                    
                    unite(u, v);
                    remain_node--;
                    temp_w += w;
                }
            }

            if(temp_w != min_total_weight || remain_node != 1){
                ans[0].push_back(sorted_idx[i]);                
            }else{
                // Force select edge;
                remain_node = n;
                temp_w = 0;
                
                iota(parent.begin(), parent.end(), 0);
                int idx = sorted_idx[i];
                int u = edges[idx][0];
                int v = edges[idx][1];
                int w = edges[idx][2];
                if(find(find, u) != find(find, v)){                    
                    unite(u, v);
                    remain_node--;
                    temp_w += w;
                }

                for(int j = 0; j < m; j++){
                    if(i == j) continue;

                    int idx = sorted_idx[j];
                    int u = edges[idx][0];
                    int v = edges[idx][1];
                    int w = edges[idx][2];

                    if(find(find, u) != find(find, v)){                    
                        unite(u, v);
                        remain_node--;
                        temp_w += w;
                    }
                }

                if(temp_w == min_total_weight && remain_node == 1){
                    ans[1].push_back(sorted_idx[i]);          
                }
            }
        }

        return ans;
    }
};