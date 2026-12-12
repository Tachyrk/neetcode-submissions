class Solution {
public:
    bool canTraverseAllPairs(vector<int>& nums) {
        static const vector<int> min_prime = []{
            vector<int> table(100001, -1);
            table[1] = 1;
            for(int i = 2; i<= 100000; i++){
                if(table[i] == -1){
                    table[i] = i;
                    for(long long j = 1LL * i * i; j <= 100000; j += i){
                        if(table[j] == -1){
                            table[j] = i;
                        }                        
                    }
                }
            }
            return table;
        }();

        int n = nums.size();
        if(n == 1) return true;
        unordered_set<int> visited(nums.begin(), nums.end());
        int group = visited.size();

        vector<int> parent(100001, 0);
        iota(parent.begin(), parent.end(), 0);

        auto find = [&](auto & self, int x)->int{
            return parent[x] == x ? x : parent[x] = self(self, parent[x]);
        };

        auto unite = [&](int a, int b)->void{
            int roota = find(find, a);
            int rootb = find(find, b);

            if(roota != rootb){
                parent[roota] = rootb;
            }
            return;
        };

        for(int i = 0; i < n; i++){
            int temp = nums[i];
            if(temp == 1) return false;
            while(temp > 1){
                int factor = min_prime[temp];
                if(visited.find(factor) == visited.end()){
                    group++;
                    visited.insert(factor);
                }
                if(find(find, factor) != find(find, nums[i])){
                    unite(factor, nums[i]);
                    group--;
                }
                while(temp % factor == 0) temp /= factor;
            }
        }


        return group == 1;
    }
};