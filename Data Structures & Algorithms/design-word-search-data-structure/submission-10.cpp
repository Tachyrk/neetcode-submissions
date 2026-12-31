class WordDictionary {
public:
    struct TRIE{
        TRIE* child[26];
        bool isEnd;

        TRIE(){
            for(int i = 0; i < 26; i++){
                child[i] = nullptr;
            }
            isEnd = false;
        }

        ~TRIE(){
            for(int i = 0; i < 26; i++){
                delete child[i];
            }            
        }
    };

    TRIE* root;
    WordDictionary() :root(new TRIE()) {
        
    }
    
    void addWord(string word) {
        int n = word.size();
        TRIE* current = root;
        for(int i = 0; i < n; i++){
            int c = word[i] - 'a';
            if(!current->child[c]){
                current->child[c] = new TRIE();
            }
            current = current->child[c];
        }
        current->isEnd = true;
        return;
    }
    
    bool search(string word) {
       int n = word.size();
       TRIE* current = root;

        auto dfs = [&](auto &self, TRIE* node, int idx)->bool{            
            if(idx > n) return false;
            if(!node) return false;
            for(int i = idx; i < n; i++){
                if(word[i] == '.'){
                    for(int j = 0; j < 26; j++){
                        if(node->child[j] && self(self, node->child[j], i + 1)){
                            return true;
                        }
                    }
                    return false;
                }else{
                    int c = word[i] - 'a';
                    if(!node->child[c]) return false;
                    node = node->child[c];
                }
            }
            return node->isEnd;
        };

        return dfs(dfs, current, 0);  
    }
};
