class Solution {
public:
    string decodeString(string s) {
        stack<int> multi;
        stack<string> st;
        st.push("");
        int n = s.size();
        int i = 0;
        int coef = 0;
        while(i < n){            
            if(s[i] == '['){
                multi.push(coef);
                st.push("");
                coef = 0;
            }else if(s[i] == ']'){
                int count = multi.top();
                multi.pop();
                string base = std::move(st.top());
                st.pop();

                string res;
                res.reserve(base.size() * count);
                while (count--) {
                    res += base;
                }
                st.top() += res;
            }else if(s[i] >= '0' && s[i] <= '9'){
                coef = coef * 10 + (s[i] - '0');
            }else{
                st.top().push_back(s[i]);
            }
            i++;
        }

        return st.top();
    }
};