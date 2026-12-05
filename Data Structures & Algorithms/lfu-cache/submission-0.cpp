class LFUCache {
private:
    struct Node {
        int key;
        int val;
        int cnt;
        Node* next;
        Node* prev;
        Node(int k, int v, int c = 1)
            : key(k), val(v), cnt(c), next(nullptr), prev(nullptr) {}
    };

    struct ListNode {
        int freq;
        ListNode* next_list;
        ListNode* prev_list;
        Node* head;
        Node* tail;
        int node_cnt;

        ListNode(int f = 0)
            : freq(f), next_list(nullptr), prev_list(nullptr), node_cnt(0) {
            head = new Node(-1, -1, 0);
            tail = new Node(-1, -1, 0);
            head->next = tail;
            tail->prev = head;
        }

        ~ListNode() {
            Node* cur = head->next;
            while (cur != tail) {
                Node* nxt = cur->next;
                delete cur;
                cur = nxt;
            }
            delete head;
            delete tail;
        }
    };

    int cap;
    ListNode* list_head;
    ListNode* list_tail;
    unordered_map<int, Node*> key_node_map;
    unordered_map<int, ListNode*> freq_list_map;

    void list_add_after(ListNode* prev_list, ListNode* new_list) {
        new_list->next_list = prev_list->next_list;
        new_list->prev_list = prev_list;
        prev_list->next_list = new_list;
        new_list->next_list->prev_list = new_list;
    }

    void list_remove(ListNode* list) {
        list->prev_list->next_list = list->next_list;
        list->next_list->prev_list = list->prev_list;
        list->next_list = nullptr;
        list->prev_list = nullptr;
    }

    void node_add_back(ListNode* list, Node* node) {
        Node* last = list->tail->prev;
        node->next = list->tail;
        node->prev = last;
        last->next = node;
        list->tail->prev = node;
        list->node_cnt++;
    }

    void node_remove(ListNode* list, Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->next = nullptr;
        node->prev = nullptr;
        list->node_cnt--;
    }

    void promote_node(Node* node, int new_val, bool update_val) {
        int old_freq = node->cnt;
        int new_freq = old_freq + 1;
        ListNode* old_list = freq_list_map[old_freq];

        if (update_val) {
            node->val = new_val;
        }
        node->cnt = new_freq;

        node_remove(old_list, node);

        ListNode* target_list = nullptr;
        auto it_next = freq_list_map.find(new_freq);
        if (it_next == freq_list_map.end()) {
            target_list = new ListNode(new_freq);
            freq_list_map[new_freq] = target_list;
            list_add_after(old_list, target_list);
        } else {
            target_list = it_next->second;
        }

        node_add_back(target_list, node);

        if (old_list->node_cnt == 0) {
            list_remove(old_list);
            freq_list_map.erase(old_freq);
            delete old_list;
        }
    }

    void evict_one() {
        ListNode* min_list = list_head->next_list;
        if (min_list == list_tail) return;

        Node* victim = min_list->head->next;
        node_remove(min_list, victim);
        key_node_map.erase(victim->key);
        delete victim;

        if (min_list->node_cnt == 0) {
            int f = min_list->freq;
            list_remove(min_list);
            freq_list_map.erase(f);
            delete min_list;
        }
    }

public:
    LFUCache(int capacity) : cap(capacity) {
        list_head = new ListNode(0);
        list_tail = new ListNode(0);
        list_head->next_list = list_tail;
        list_tail->prev_list = list_head;
    }

    ~LFUCache() {
        ListNode* cur = list_head->next_list;
        while (cur != list_tail) {
            ListNode* nxt = cur->next_list;
            delete cur;
            cur = nxt;
        }
        delete list_head;
        delete list_tail;
    }

    int get(int key) {
        if (cap <= 0) return -1;
        auto it = key_node_map.find(key);
        if (it == key_node_map.end()) return -1;

        Node* node = it->second;
        int ans = node->val;
        promote_node(node, ans, false);
        return ans;
    }

    void put(int key, int value) {
        if (cap <= 0) return;

        auto it = key_node_map.find(key);
        if (it != key_node_map.end()) {
            promote_node(it->second, value, true);
            return;
        }

        if (static_cast<int>(key_node_map.size()) >= cap) {
            evict_one();
        }

        Node* new_node = new Node(key, value, 1);
        key_node_map[key] = new_node;

        ListNode* freq1_list = nullptr;
        auto it_f1 = freq_list_map.find(1);
        if (it_f1 == freq_list_map.end()) {
            freq1_list = new ListNode(1);
            freq_list_map[1] = freq1_list;
            list_add_after(list_head, freq1_list);
        } else {
            freq1_list = it_f1->second;
        }

        node_add_back(freq1_list, new_node);
    }
};