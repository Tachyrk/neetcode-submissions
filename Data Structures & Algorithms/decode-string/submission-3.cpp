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
                string base = st.top();
                string res = "";                
                for(int i = 0; i < multi.top(); i++){
                    res += base;
                }
                st.pop();
                multi.pop();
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