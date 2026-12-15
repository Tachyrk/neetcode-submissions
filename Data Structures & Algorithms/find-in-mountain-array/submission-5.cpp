/**
 * // This is the MountainArray's API interface.
 * // You should not implement it, or speculate about its implementation
 * class MountainArray {
 *   public:
 *     int get(int index);
 *     int length();
 * };
 */

class Solution {
public:
    int findInMountainArray(int target, MountainArray &mountainArr) {
        int n = mountainArr.length();
        int l = 0, r = n - 1;
        int peak_val = 0;
        int peak_idx = -1;

        //find peak first;
        while(l <= r){
            int mid = l + (r - l) / 2;
            int pivot = mountainArr.get(mid);
            if(pivot > peak_val){
                peak_val = pivot;
                peak_idx = mid;                
            }            
            if(mid > 0){
                if(mountainArr.get(mid - 1) > pivot){
                    r = mid - 1;
                }else{
                    l = mid + 1;
                }
            }else{
                if(mountainArr.get(mid + 1) > pivot){
                    l = mid + 1;
                }else{
                    r = mid - 1;
                }
            }
        }

        if(peak_val == target) return peak_idx;
        
        auto binary_search = [&](int start, int end, int dir)->int{                 
            while(start <= end){
                int mid = start + (end - start) / 2;
                int pivot = mountainArr.get(mid) * dir;
                if(pivot == target * dir) return mid;
                if(pivot < target * dir){
                    start = mid + 1;
                }else{
                    end = mid - 1;
                }
            }
            return -1;
        };

        int res = -1;
        res = binary_search(0, peak_idx - 1, 1);
        if(res != -1) return res;

        res = binary_search(peak_idx + 1, n - 1, -1);
        if(res != -1) return res;
        return -1;
    }
};