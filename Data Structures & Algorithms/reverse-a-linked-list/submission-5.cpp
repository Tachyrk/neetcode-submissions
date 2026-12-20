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
    ListNode* reverseList(ListNode* head) {
        // Base case: 如果串列為空，或是只有一個節點，不需要反轉，直接回傳自己
        if (head == NULL || head->next == NULL) {
            return head;
        }

        // 遞迴反轉剩下的串列
        // p 會是反轉後的新頭節點（以 1->2->3 為例，p 最後會是 3）
        ListNode* p = reverseList(head->next);

        // 核心邏輯：將下一個節點的 next 指回自己
        // 此時 head 是 1，head->next 是 2
        // 所以這行等於是讓 2 的 next 指向 1
        head->next->next = head;

        // 當前節點變成尾巴，必須指向 NULL，否則會產生循環（Cycle）
        head->next = NULL;

        return p;
    }
};
