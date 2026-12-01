class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> mp;
        mp.reserve(nums.size() + 1);
        int sum = 0, ans = 0;
        mp[0] = 1;
        for(int num : nums){
            sum += num;

            if(auto it = mp.find(sum - k); it != mp.end()){
                ans += it->second;
            }

            mp[sum]++;
        }

        return ans;
    }
};