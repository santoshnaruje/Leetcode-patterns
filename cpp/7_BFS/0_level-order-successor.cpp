/**
 *
 * Problem:
 * Given a binary tree and a node, find the level order successor of the given node
 * in the tree. The level order successor is the node that appears right after the
 * given node in the level order traversal.
 *
 *
 * Example 1:
 * Input: [1, 2, 3, 4, 5], 3
 * Output: 4
 *
 * Example 2:
 * Input: [12, 7, 1, null, 9, 10, 5], 9
 * Output: 10
 *
 *
 * Time: O(n)
 * Space: O(n)
 *
 * @param TreeNode* root
 * @param int nodeValue
 * @return TreeNode*
 */
#include "_utils.h"
#include <queue>
#include <iostream>

using namespace std;

TreeNode* levelOrderSuccessor(TreeNode* root, int nodeValue) {
  if (!root) {
    return nullptr;
  }

  queue<TreeNode*> queue;
  queue.push(root);
  while (!queue.empty()) {
    TreeNode* node = queue.front();
    queue.pop();
    if (node->left) {
      queue.push(node->left);
    }
    if (node->right) {
      queue.push(node->right);
    }
    /**
     * Follow the traditional BFS traversal process, if the value is found, break
     * the loop. Note here we always push the children nodes to the queue first
     * before breaking, so when the value is found, its successor should already
     * in the queue (unless it's the last node), the first node in the queue is
     * what we want.
     */
    if (node->val == nodeValue) {
      break;
    }
  }
  if (!queue.empty()) {
    return queue.front();
  }
  return nullptr;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5};
  TreeNode* tree1 = buildTreeBFS(arr1);
  TreeNode* result1 = levelOrderSuccessor(tree1, 3);
  if (result1) {
    cout << result1->val << endl; // 4
  }
  
  vector<int> arr2 = {12, 7, 1, -1, 9, 10, 5};
  TreeNode* tree2 = buildTreeBFS(arr2);
  TreeNode* result2 = levelOrderSuccessor(tree2, 9);
  if (result2) {
    cout << result2->val << endl; // 10
  }
  
  return 0;
}

