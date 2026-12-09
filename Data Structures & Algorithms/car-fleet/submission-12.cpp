class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<pair<int, int>> car;
        car.reserve(n);
        for(int i = 0; i < n; i++){
            car.push_back({position[i], speed[i]});
        }
        sort(car.begin(), car.end());

        int ans = 1;
        int base = n - 1;
        for(int i = n - 2; i >= 0; i--){
            //time to target = (target - position) / speed;
            //tbase > tcurrent -> merge -> (target - position[base]) * speed[curr] > (target - position[curr]) / tbase

            long long dBase = target - car[base].first;
            long long dCurr = target - car[i].first;
            int vBase = car[base].second;
            int vCurr = car[i].second;
            long long tBase = dBase * vCurr;
            long long tCurr = dCurr * vBase;

            if(tBase < tCurr){
                ans++;
                base = i;
            }
        }

        return ans;
    }
};
