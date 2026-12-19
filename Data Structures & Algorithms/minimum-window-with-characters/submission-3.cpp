class Solution {
public:
    string minWindow(string s, string t) {
        int freq[256] = {0};
        int m = s.size(), n = t.size();
        if(n > m) return "";

        int count = 0;
        for(int i = 0; i < n; i++){
            if(freq[t[i]] == 0) count--;
            freq[t[i]]--;
        }

        string_view st(s);
        string_view res;
        int len = INT_MAX;
        for(int l = 0, r = 0; r < m; r++){
            freq[s[r]]++;
            if(freq[s[r]] == 0) count++;
            while(count == 0){
                if(r - l + 1 < len){
                    res = st.substr(l, r - l + 1);
                    len = r - l + 1;
                }
                if(freq[s[l]] == 0) count--;
                freq[s[l++]]--;
            }
        }

        return string(res);
    }
};
