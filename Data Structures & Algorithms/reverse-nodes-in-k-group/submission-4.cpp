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
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (k == 1 || !head) return head;
        ListNode dummy = ListNode(0);
        dummy.next = head;
        ListNode* current = &dummy, *prev_block = &dummy;
        ListNode* node;
        int cnt = 0;
        while(1){
            while(current){
                current = current->next;
                cnt++;
                if(cnt == k) break;
            }
            if(!current) break;           
            current = prev_block->next;
            for(int i = 0; i < k - 1; i++){
                node = current->next;
                current->next = current->next->next;
                node->next = prev_block->next;
                prev_block->next = node;
            }

            prev_block = current;
            cnt = 0;
        }

        return dummy.next;
    }
};
