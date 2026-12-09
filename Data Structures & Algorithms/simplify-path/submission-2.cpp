class Solution {
public:
    string simplifyPath(string path) {        
        int n = path.size();
        vector<string_view> st;       
        st.reserve(n);
        int i = 0;
        string_view path_view(path);
        
        while(i < n){
            size_t next = path_view.find('/', i + 1);
            if(next == string_view::npos){
                next = n; // 找不到下一個 '/' 代表這段一直延伸到字串結尾
            }
            
            string_view str = path_view.substr(i + 1, next - (i + 1));
            if(str == "" || str == "."){
                // Do nothing (跳過連續斜線與當前目錄)
            }else if(str == ".."){
                if(!st.empty()){
                    st.pop_back(); // 確保非空才 pop
                }
            }else{
                st.push_back(str);
            }
            i = next;
        }

        if(st.empty()) return "/";

        string ans = "";
        for(int i = 0; i < st.size(); i++){
            ans.push_back('/');
            ans += st[i];
        }

        return ans;
    }
};