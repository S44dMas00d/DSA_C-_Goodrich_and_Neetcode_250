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

class Solution {
private:
    struct Indices {
        int inorderIdx;
        int postorderIdx;
    };

public:
    TreeNode* buildBalancedTreeHelper(vector<int>& inorder, int startIdx, int endIdx)
    {
        if (startIdx == endIdx) {
            return new TreeNode(inorder[startIdx]);
        }
        int rootIdx = startIdx + ((endIdx - startIdx) / 2);
        TreeNode* leftSubtreeRoot = buildBalancedTreeHelper(inorder, startIdx, rootIdx - 1);
        TreeNode* rightSubtreeRoot = buildBalancedTreeHelper(inorder, rootIdx + 1, endIdx);
        TreeNode* rootUpperSubtree = new TreeNode(inorder[rootIdx]);
        rootUpperSubtree->left = leftSubtreeRoot;
        rootUpperSubtree->right = rightSubtreeRoot;
        return rootUpperSubtree;
    }

    TreeNode* buildTreeHelper(unordered_map<int, Indices>& index_map,
        vector<int>& inorder, vector<int>& postorder,
        int startIdxInorder, int endIdxInorder, int endIdxPostorder)
    {
        if (startIdxInorder > endIdxInorder) { // new
            return nullptr;
        }
        if (startIdxInorder == endIdxInorder) {
            return new TreeNode(inorder[endIdxInorder]);
        }
        int rootIdxInorder = index_map[postorder[endIdxPostorder]].inorderIdx;
        // args for the left subtree:
        int startIdxInorderLeft = startIdxInorder;
        int endIdxInorderLeft = rootIdxInorder - 1; // hack removed
        int endIdxPostorderLeft = endIdxPostorder - (endIdxInorder - rootIdxInorder) - 1; // fixed
        TreeNode* leftSubtreeRoot = buildTreeHelper(index_map, inorder, postorder,
            startIdxInorderLeft, endIdxInorderLeft, endIdxPostorderLeft);
        // args for the right subtree:
        int startIdxInorderRight = rootIdxInorder + 1;
        int endIdxInorderRight = endIdxInorder;
        int endIdxPostorderRight = endIdxPostorder - 1;
        TreeNode* rightSubtreeRoot = buildTreeHelper(index_map, inorder, postorder,
            startIdxInorderRight, endIdxInorderRight, endIdxPostorderRight);
        TreeNode* rootUpperSubtree = new TreeNode(inorder[rootIdxInorder]);
        rootUpperSubtree->left = leftSubtreeRoot;
        rootUpperSubtree->right = rightSubtreeRoot;
        return rootUpperSubtree;
    }

    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder)
    {
        int startIdx = 0;
        int endIdx = static_cast<int>(inorder.size()) - 1;
        unordered_map<int, Indices> index_map;
        for (int i = 0; i <= endIdx; i++) {
            index_map[inorder[i]].inorderIdx = i;
        }
        for (int i = 0; i <= endIdx; i++) {
            index_map[postorder[i]].postorderIdx = i;
        }
        return buildTreeHelper(index_map, inorder,
            postorder, startIdx, endIdx, endIdx);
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

    // case 1
    TreeNode* root = new TreeNode(3);
    {
        root->left = new TreeNode(9);
        root->right = new TreeNode(20);

        // root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(10);

        root->right->left = new TreeNode(15);
        root->right->right = new TreeNode(7);

        // root->left->left->left = new TreeNode(2);
        // root->left->left->right = new TreeNode(6);

        // root->left->right->left = new TreeNode(8);
        // root->left->right->right = new TreeNode(12);

        // root->right->left->left = new TreeNode(13);
        root->right->left->right = new TreeNode(18);

        root->right->right->left = new TreeNode(14);
        // root->right->right->right = new TreeNode(21);
    }
    vector<int> inOrderArr;
    Sol.inorderPrint(root, inOrderArr);
    for (size_t i = 0; i < inOrderArr.size(); i++) {
        cout << inOrderArr[i] << ", ";
    }
    cout << endl;

    vector<int> postOrderArr;
    Sol.postorderPrint(root, postOrderArr);
    for (size_t i = 0; i < postOrderArr.size(); i++) {
        cout << postOrderArr[i] << ", ";
    }

    cout << endl;

    // [9,3,15,20,7]
    // [9,15,7,20,3]
    vector<int> inOrderArray { 9, 10, 3, 15, 18, 20, 14, 7 };
    vector<int> postOrderArray { 10, 9, 18, 15, 14, 7, 20, 3 };
    TreeNode* root_res = Sol.buildTree(inOrderArray, postOrderArray);
    cout << root_res->val << endl;

    return 0;
}