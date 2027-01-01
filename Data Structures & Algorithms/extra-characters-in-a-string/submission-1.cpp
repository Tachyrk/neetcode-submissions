class Solution {
public:
    struct TRIE{
        TRIE* child[26];
        int length;
        TRIE(){
            for(int i = 0; i < 26; i++){
                child[i] = nullptr;
            }
            length = 0;
        }
        ~TRIE(){
            for(int i = 0; i < 26; i++){
                delete child[i];
            }
        }
    };

    int minExtraChar(string s, vector<string>& dictionary) {
        TRIE root = TRIE();        

        auto add_word = [&](string &word)->void{
            TRIE* current = &root;
            int len = word.size();
            for(int i = 0; i < len; i++){
                int c = word[i] - 'a';
                if(!current->child[c]){
                    current->child[c] = new TRIE();
                }
                current = current->child[c];
            }
            current->length = len;
            return;
        };

        for(auto &dict : dictionary){
            add_word(dict);
        }
        int idx = 0;
        int n = s.size();
        vector<int> dp(n + 1);
        iota(dp.begin(), dp.end(), 0);

        auto searchTRIE = [&]()->void{
            TRIE* current = &root;
            int j = 0;
            while(idx + j < n){
                int c = s[idx + j] - 'a';
                if(!current->child[c]) return;
                current = current->child[c];
                if(current->length){
                    dp[idx + current->length] = min(dp[idx + current->length], dp[idx]);
                }
                j++;
            }
            return;            
        };

        for(idx = 0; idx < n; idx++){
            dp[idx + 1] = min(dp[idx + 1], dp[idx] + 1);
            searchTRIE();
        }
        return dp[n];
    }
};