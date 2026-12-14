class Solution {
public:
    int findMin(vector<int> &nums) {
        int n = nums.size();
        int l = 0, r = n - 1;
        int res = nums[0];
        while(l <= r){
            int mid = l + (r - l) / 2;
            if(nums[mid] <= nums[r]){
                res = min(res, nums[mid]);
                r = mid - 1;
            }else{
                l = mid + 1;
            }
        }
        return res;
    }
};
