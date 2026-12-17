class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        int freq[26] = {0};
        int m = s1.size(), n = s2.size();
        if(m > n) return false;
        int cnt = 0;
        for(int i = 0; i < m; i++){
            int c = s1[i] - 'a';
            if(freq[c] == 0){
                cnt++;
            }
            freq[c]--;
        }

        for(int l = 0, r = 0; r < n; r++){
            int rc = s2[r] - 'a';
            freq[rc]++;
            if(freq[rc] == 0) cnt--;

            while(cnt == 0 && (r - l + 1) > m){
                int c = s2[l] - 'a';
                if(freq[c] == 0) cnt++;
                freq[c]--;
                l++;
            }
            if(cnt == 0 && (r - l + 1) == m) return true;
        }
        return false;
    }
};
