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
public:
    void kthLargestLevelSumHelper(TreeNode* node, int depth, vector<long long>& indexLevelSumsArr)
    {
        if (!node) {
            return;
        }
        if (depth >= static_cast<int>(indexLevelSumsArr.size())) {
            indexLevelSumsArr.push_back(0);
        }
        indexLevelSumsArr[depth] += node->val;
        kthLargestLevelSumHelper(node->left, depth + 1, indexLevelSumsArr);
        kthLargestLevelSumHelper(node->right, depth + 1, indexLevelSumsArr);
    }

    void quickSortHelper(vector<long long>& arr, int start, int end)
    {
        if (start >= end) {
            return;
        }
        int p = start;
        for (int i = start + 1; i <= end; i++) {
            if (arr[i] < arr[start]) {
                p++;
                swap(arr[p], arr[i]);
            }
        }
        swap(arr[start], arr[p]);
        quickSortHelper(arr, start, p - 1);
        quickSortHelper(arr, p + 1, end);
    }

    long long kthLargestLevelSum(TreeNode* root, int k)
    {
        vector<long long> indexLevelSumsArr;
        kthLargestLevelSumHelper(root, 0, indexLevelSumsArr);
        int len = static_cast<int>(indexLevelSumsArr.size());
        if (k > len) {
            return -1;
        }

        vector<long long> temp_vec(k, 0);
        for (int i = 0; i < len; i++) {
            vector<long long>::iterator smallest
                = min_element(temp_vec.begin(), temp_vec.end());
            if (*smallest < indexLevelSumsArr[i]) {
                *smallest = indexLevelSumsArr[i];
            }
        }
        return *min_element(temp_vec.begin(), temp_vec.end());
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

    TreeNode N1(1);
    TreeNode N2(2);
    TreeNode N3(3);
    TreeNode N4(4);
    TreeNode N5(5);
    TreeNode N6(6);
    TreeNode N7(7);
    TreeNode N8(8);
    TreeNode N9(9);
    TreeNode N10(10);

    N5.left = &N8;
    N5.right = &N9;
    N9.left = &N3;
    N9.right = &N7;
    N8.left = &N2;
    N8.right = &N1;
    N2.left = &N4;
    N2.right = &N6;

    long long res = Sol.kthLargestLevelSum(&N5, 2);
    cout << res << endl;

    // vector<int> res;
    // Sol.preorderPrint(resRootNode, res);
    // for (size_t i = 0; i < res.size(); i++) {
    //     cout << res[i] << endl;
    // }

    // vector<int> test_arr = { 3, 1, 4, 5, 6, 2 };
    // Sol.quickSortHelper(test_arr, 0, static_cast<int>(test_arr.size()) - 1);
    // for (size_t i = 0; i < test_arr.size(); i++) {
    //     cout << test_arr[i] << endl;
    // }

    return 0;
}