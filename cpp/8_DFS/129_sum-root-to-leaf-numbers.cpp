/**
 *
 * Problem:
 * Given a binary tree where each node can only have a digit (0-9) value, each
 * root-to-leaf path will represent a number. Find the total sum of all the numbers
 * represented by all paths.
 * https://leetcode.com/problems/sum-root-to-leaf-numbers/
 *
 * Example 1:
 * Input: [1, 7, 9, null, null, 2, 9]
 * Output: 408
 * Explanation: The sum of all path numbers: 17 + 192 + 199
 *
 * Example 2:
 * Input: [1, 0, 1, null, 1, 6, 5]
 * Output: 332
 * Explanation: The sum of all path numbers: 101 + 116 + 115
 *
 *
 * Time: O(n)
 * Space: O(h) <- recursion stack
 *
 * @param TreeNode* root
 * @return int
 */
#include "_utils.h"
#include <iostream>

using namespace std;

int traverse(TreeNode* node, int curSum) {
  if (!node) {
    return 0;
  }
  /**
   * Similar as 113_path-sum-ii, the only differences is here the `doVisit` is to
   * treat the path as a number.
   */
  curSum = curSum * 10 + node->val;
  if (!node->left && !node->right) {
    return curSum;
  }
  /**
   * What's the return value of the `traverse` here?
   *
   * For each node passed in, we get `leftValue/rightValue` at the end, so at that
   * moment we must finish visiting the node, so the very first time when we have
   * both `leftValue` and `rightValue`, it just finishes visiting the left child and
   * the right child of a level (h - 1) node, so the sum will be the two path numbers
   * which passes that node. For example, the example 1 tree above, the first node
   * being fully visited (both left/right children has been visited) is the node 9,
   * at that moment, leftValue=192, rightValue=199.
   *
   * Note: utilise the return value of the recursion can prevent creating unnecessary
   * global variables, for example, if we ignore the return value, we need to maintain
   * a `totalSum` and add number to that variable every time we reach the leaf node.
   */
  int leftValue = traverse(node->left, curSum);
  int rightValue = traverse(node->right, curSum);
  return leftValue + rightValue;
}

int sumOfRootToLeafNumbers(TreeNode* root) {
  return traverse(root, 0);
}

// Test
int main() {
  vector<int> arr1 = {1, 7, 9, -1, -1, 2, 9};
  TreeNode* tree1 = buildTreeBFS(arr1);
  cout << sumOfRootToLeafNumbers(tree1) << endl; // 408
  
  vector<int> arr2 = {1, 0, 1, -1, 1, 6, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  cout << sumOfRootToLeafNumbers(tree2) << endl; // 332
  
  return 0;
}

