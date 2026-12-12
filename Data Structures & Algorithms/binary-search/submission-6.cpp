class Solution {
public:
    int search(vector<int>& nums, int target) {
        int n = nums.size();
        int left = 0,  right = n - 1;

        while(left <= right){
            int mid = left + (right - left) / 2;
            if(target <= nums[mid]){
                right = mid - 1;
            }else{
                left = mid + 1;
            }
        }
        if(left == -1 || left >= n) return -1;
        return nums[left] == target ? left : -1;
    }
};
