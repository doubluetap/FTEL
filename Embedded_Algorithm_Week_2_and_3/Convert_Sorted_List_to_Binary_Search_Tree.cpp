 
class Solution {
public:
    TreeNode* build(ListNode* &head, int n){
        if(n <= 0) return nullptr;

        TreeNode* left = build(head, n/2);

        TreeNode* root = new TreeNode(head->val);
        root->left = left;

        head = head->next;

        root->right = build(head, n - n/2 - 1);

        return root;
    }

    int getSize(ListNode* head){
        int cnt = 0;
        while(head){
            cnt++;
            head = head->next;
        }
        return cnt;
    }

    TreeNode* sortedListToBST(ListNode* head) {
        int n = getSize(head);
        return build(head, n);
    }
};