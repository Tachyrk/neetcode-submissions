class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        int l = 1, r = 0;
        for(int num : nums){
            l = max(l, num);
            r += num;
        }
        

        auto cal_groups = [&](int limit)->int{
            int res = 1;
            int sum = 0;
            for(int num : nums){
                if(sum + num > limit){
                    res++;
                    sum = num;
                }else{
                    sum += num;
                }
            }
            return res;
        };

        while(l <= r){
            int mid = l + (r - l) / 2;
            int groups = cal_groups(mid);
            cout << "l = "<< l << " r = "<< r << " mid = "<< mid << "groups = "<< groups << endl;
            if(groups <= k){
                r = mid - 1;
            }else{
                l = mid + 1;
            }
        }

        return l;
    }
};