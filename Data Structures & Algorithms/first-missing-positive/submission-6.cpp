class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();
        bool has_one = false;
        for(int i = 0; i < n; i++){
            if(nums[i] == 1) has_one = true;
            else if(nums[i] <= 0 || nums[i] > n){
                nums[i] = 1;
            }
        }

        if(!has_one) return 1;

        for(int i = 0; i < n; i++){
            int x = abs(nums[i]) - 1;
            if(nums[x] > 0) nums[x] *= -1;
        }

        for(int i = 0; i < n; i++){            
            if(nums[i] > 0) return i + 1;
        }
        return n + 1;
    }
};