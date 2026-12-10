class FreqStack {
public:
    unordered_map<int, int> mp;
    vector<vector<int>> st;
    int max_freq;
    FreqStack() :st(1000) {
        max_freq = 0;
    }
    
    void push(int val) {
        mp[val]++;
        st[mp[val]].push_back(val);
        max_freq = max(max_freq, mp[val]);
    }
    
    int pop() {
        int res = st[max_freq].back();
        mp[res]--;
        st[max_freq].pop_back();
        if(st[max_freq].empty()) max_freq--;
        return res;
    }
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */