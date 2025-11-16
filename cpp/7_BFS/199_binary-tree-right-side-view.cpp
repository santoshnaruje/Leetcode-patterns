/**
 *
 * Problem:
 * Given a binary tree, return an array containing nodes in its right view. The right
 * view of a binary tree is the set of nodes visible when the tree is seen from the
 * right side.
 * https://leetcode.com/problems/binary-tree-right-side-view/
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5, 6, 7]
 * Output: [1, 3, 7]
 *
 * Example 2:
 * Input: [12, 7, 1, null, 9, 10, 5, 3]
 * Output: [12, 1, 5, 3]
 *
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param TreeNode* root
 * @return vector<int>
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

vector<int> rightViewOfBinaryTree(TreeNode* root) {
  if (!root) {
    return {};
  }
  vector<int> result;
  queue<TreeNode*> levelNodes;
  levelNodes.push(root);
  while (!levelNodes.empty()) {
    int levelLength = levelNodes.size();
    for (int i = 0; i < levelLength; i++) {
      TreeNode* node = levelNodes.front();
      levelNodes.pop();
      if (node->left) {
        levelNodes.push(node->left);
      }
      if (node->right) {
        levelNodes.push(node->right);
      }
      /**
       * The key logic is here: the right view of the tree actually contains the last
       * node for each level (similarly the left view of the tree contains the first
       * node for each level), so here we just do the normal BFS level traversal, and
       * put the last node's value into the result array.
       */
      if (i == levelLength - 1) {
        result.push_back(node->val);
      }
    }
  }
  return result;
}

/**
 * A recursive solution which does not require storing all level nodes. The key
 * logic is to do DFS traversal but visiting the right node first, because we need
 * to add the rightmost node to the result array.
 */
void rightView(TreeNode* node, int depth, vector<int>& values) {
  if (!node) {
    return;
  }
  /**
   * When to put the node value to the result array? If the result array's length
   * is equal to the current depth, that means for this depth (0 based), the node
   * value is not pushed yet. So this check can make sure for a level, only the
   * first visited node will be pushed, since we starting from the right child,
   * the first visited node is guaranteed to be the rightmost node.
   */
  if (values.size() == depth) {
    values.push_back(node->val);
  }
  rightView(node->right, depth + 1, values);
  rightView(node->left, depth + 1, values);
}

vector<int> rightViewOfBinaryTreeRecursive(TreeNode* root) {
  vector<int> values;
  rightView(root, 0, values);
  return values;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7};
  TreeNode* tree1 = buildTreeBFS(arr1);
  vector<int> result1 = rightViewOfBinaryTree(tree1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [1, 3, 7]
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5, 3};
  TreeNode* tree2 = buildTreeBFS(arr2);
  vector<int> result2 = rightViewOfBinaryTree(tree2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // [12, 1, 5, 3]
  
  return 0;
}

