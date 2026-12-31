class Solution {
public:
    struct TRIE{
        TRIE *child[26];
        string word;
        TRIE(){
            for(int i = 0; i < 26; i++){
                child[i] = nullptr;
            }
            word = "";
        }
        ~TRIE(){
            for(int i = 0; i < 26; i++){
                delete child[i];
            }
        }
    };
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        int m = board.size(), n = board[0].size();
        vector<string> ans;
        ans.reserve(words.size());

        TRIE root = TRIE();
        TRIE* rootptr = &root;

        auto addword = [&](TRIE* current, string &word)->void{
            int n = word.size();
            for(int i = 0; i < n; i++){
                int c = word[i] - 'a';
                if(!current->child[c]){
                    current->child[c] = new TRIE();
                }
                current = current->child[c];
            }
            current->word = word;
            return;
        };

        int x_dir[4] = {1, 0, -1, 0};
        int y_dir[4] = {0, 1, 0, -1};

        auto dfs = [&](auto &self, TRIE* current, int x, int y)->void{
            if(!current) return;
            if(current->word != ""){
                ans.push_back(current->word);
                current->word = "";
            }
            char c = board[x][y];
            board[x][y] = '.';
            for(int nd = 0; nd < 4; nd++){
                int nx = x + x_dir[nd];
                int ny = y + y_dir[nd];
                if(nx >= 0 && nx < m && ny >= 0 && ny < n){
                    if(board[nx][ny] != '.'){
                        int idx = board[nx][ny] - 'a';
                        if(current->child[idx]){
                            self(self, current->child[idx], nx, ny);
                        }
                    }
                }
            }
            board[x][y] = c;
            return;
        };

        for(auto &s : words){
            addword(rootptr, s);
        }

        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                int idx = board[i][j] - 'a';
                if(rootptr->child[idx]){
                    dfs(dfs, rootptr->child[idx], i, j);
                }                
            }
        }

        return ans;
    }
};
