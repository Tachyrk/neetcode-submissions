class PrefixTree {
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

    TRIE *root;
    PrefixTree() {
        root = new TRIE();
    }
    
    void insert(string word) {
        int n = word.size();
        TRIE *current = root;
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
        TRIE *current = root;
        for(int i = 0; i < n; i++){
            int c = word[i] - 'a';
            if(!current->child[c]){
                return false;
            }
            current = current->child[c];
        }         
        return current->isEnd;
    }
    
    bool startsWith(string prefix) {
        int n = prefix.size();
        TRIE *current = root;
        for(int i = 0; i < n; i++){
            int c = prefix[i] - 'a';
            if(!current->child[c]){
                return false;
            }
            current = current->child[c];
        }         
        return true;
    }
};
