/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:
    struct MyComp{
        bool operator()(const auto &a, const auto &b)const{
            return a->val > b->val;
        };
    };
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        priority_queue<ListNode*, vector<ListNode *>, MyComp> pq;
        ListNode dummy = ListNode(0);
        for(ListNode* node : lists){
            if(node){
                pq.push(node);
            }            
        }

        ListNode* current = &dummy;
        while(!pq.empty()){
            ListNode* node = pq.top();
            pq.pop();
            current->next = node;
            if(node->next) pq.push(node->next);
            current = current->next;
        }
        return dummy.next;
    }
};
