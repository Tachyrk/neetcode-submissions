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
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy = ListNode(0);
        dummy.next = head;

        ListNode* prev_end = &dummy;
        int temp = left - 1;
        while(temp--){
            prev_end = prev_end->next;
        }

        ListNode* next_begin = &dummy;
        temp = right + 1;
        while(temp--){
            next_begin = next_begin->next;
        }

        ListNode* prev = next_begin, *next, *current = prev_end->next;
        while(current != next_begin){
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }

        prev_end->next = prev;

        return dummy.next;
    }
};