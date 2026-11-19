#include <iostream>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;
// Definition for a Node.
// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode()
        : val(0)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x)
        : val(x)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x)
        , left(left)
        , right(right)
    {
    }
};

struct ListNode {
    int val;
    ListNode* next;
    ListNode()
        : val(0)
        , next(nullptr)
    {
    }
    ListNode(int x)
        : val(x)
        , next(nullptr)
    {
    }
    ListNode(int x, ListNode* next)
        : val(x)
        , next(next)
    {
    }
};

class Solution {
private:
public:
    bool isSubPathHelper(ListNode* head, TreeNode* node, ListNode* start)
    {
        // first call: head is the whole list
        if (!start) {
            start = head;
        }
        // whole list matched
        if (!head) {
            return true;
        }
        if (!node) {
            return false;
        }
        // keep extending the current match
        if (head->val == node->val
            && (isSubPathHelper(head->next, node->left, start)
                || isSubPathHelper(head->next, node->right, start))) {
            return true;
        }
        // only calls that hold the full list may restart lower down
        if (head == start) {
            return isSubPathHelper(start, node->left, start)
                || isSubPathHelper(start, node->right, start);
        }
        return false;
    }

    bool isSubPath(ListNode* head, TreeNode* node)
    {
        return isSubPathHelper(head, node, nullptr);
    }

    void preorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        res.push_back(node->val);
        preorderPrint(node->left, res);
        preorderPrint(node->right, res);
    }

    void postorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        postorderPrint(node->left, res);
        postorderPrint(node->right, res);
        res.push_back(node->val);
    }

    void inorderPrint(TreeNode* node, vector<int>& res)
    {
        if (node == nullptr) {
            return;
        }
        inorderPrint(node->left, res);
        res.push_back(node->val);
        inorderPrint(node->right, res);
    }
};

int main()
{

    Solution Sol;

    // TreeNode N1(1);
    // TreeNode N2(2);
    // TreeNode N3(3);
    // TreeNode N4(4);
    // TreeNode N5(5);
    // TreeNode N6(6);
    // TreeNode N7(7);
    // TreeNode N8(8);
    // TreeNode N9(9);
    // TreeNode N10(10);

    // N5.left = &N4;
    // N5.right = &N9;
    // N4.left = &N1;
    // N4.right = &N10;
    // N9.right = &N7;

    // case 1
    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(4);
    root->right = new TreeNode(4);

    root->left->right = new TreeNode(2);
    root->left->right->left = new TreeNode(1);

    root->right->left = new TreeNode(2);
    root->right->left->left = new TreeNode(6);
    root->right->left->right = new TreeNode(8);

    root->right->left->right->left = new TreeNode(1);
    root->right->left->right->right = new TreeNode(3);

    ListNode* head = new ListNode(4);
    head->next = new ListNode(2);
    head->next->next = new ListNode(8);

    bool res = Sol.isSubPath(head, root);
    cout << res << endl;

    // case 2
    TreeNode* root2 = new TreeNode(4);

    root2->left = new TreeNode(4);
    root2->right = new TreeNode(4);

    root2->left->left = new TreeNode(1);
    root2->left->left->left = new TreeNode(2);

    ListNode* head2 = new ListNode(4);
    head2->next = new ListNode(2);

    bool res2 = Sol.isSubPath(head2, root2);
    cout << res2 << endl;

    // vector<int> res;
    // Sol.preorderPrint(resRootNode, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    return 0;
}