class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int n = nums.size();
        int l = 0, r = n - 1;
        while(l <= r){
            int mid =  l + (r - l) / 2;
            if(nums[mid] == target) return true;
            if(nums[l] == nums[r]){
                if(nums[l] == target) return true;
                l++;
                r--;
                continue;
            } 
            if(nums[mid] <= nums[r]){
                if(nums[mid] < target && target <= nums[r]){
                    l = mid + 1;
                }else{
                    r = mid - 1;
                }
            }else{
                if(nums[l] <= target && target < nums[mid]){
                    r = mid - 1;
                }else{
                    l = mid + 1;
                }
            }
        }
        return false;
    }
};