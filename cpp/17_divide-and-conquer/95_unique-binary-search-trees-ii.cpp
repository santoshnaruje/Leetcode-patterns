/**
 *
 * Problem:
 * Given a number n, write a function to return all structurally unique Binary Search
 * Trees (BST) that can store values 1 to n?
 *
 * Example 1:
 * Input: 2
 * Output: List containing root nodes of all structurally unique BSTs.
 * Explanation: Here are the 2 structurally unique BSTs storing all numbers from 1 to 2:
 *    1        2
 *     \      /
 *      2    1
 *
 * Example 2:
 * Input: 3
 * Output: List containing root nodes of all structurally unique BSTs.
 * Explanation: Here are the 5 structurally unique BSTs storing all numbers from 1 to 3.
 *
 *
 * Time: O(2^n)
 * Space: O(2^n)
 *
 * @param int n
 * @return vector<TreeNode*>
 */
#include "_utils.h"
#include <vector>

using namespace std;

vector<TreeNode*> findUniqueBSTBetween(int start, int end) {
  /**
   * Not a valid BST, because no way to split it further. The result can only
   * be a null node.
   */
  if (start > end) {
    return {nullptr};
  }
  // only possible node is a leaf node with the number itself
  if (start == end) {
    return {new TreeNode(start)};
  }
  
  vector<TreeNode*> result;
  for (int rootValue = start; rootValue <= end; rootValue++) {
    /**
     * Given `rootValue` as the root node, how many possible sub trees it can get.
     * This loop will try to use the number range from `start` to `end`, use each
     * number as root node, and try to split it to 2 parts, obviously,
     *  * range [start, rootValue - 1] will fall under left sub tree, `start` might
     * be larger than `rootValue - 1` (first loop), but it doesn't matter
     *  * range [rootValue + 1, end] will fall under right sub tree, `rootValue + 1`
     * might be larger than `end` (last loop), but it doesn't matter
     *
     * For each split, we can get all the possible sub tree roots, the sub tree
     * roots will be root node's `left` and `right`.
     */
    vector<TreeNode*> leftSubTreeRoots = findUniqueBSTBetween(start, rootValue - 1);
    vector<TreeNode*> rightSubTreeRoots = findUniqueBSTBetween(rootValue + 1, end);
    for (int i = 0; i < leftSubTreeRoots.size(); i++) {
      for (int j = 0; j < rightSubTreeRoots.size(); j++) {
        TreeNode* root = new TreeNode(rootValue);
        root->left = leftSubTreeRoots[i];
        root->right = rightSubTreeRoots[j];
        result.push_back(root);
      }
    }
  }
  return result;
}

vector<TreeNode*> findUniqueBST(int n) {
  if (n <= 0) {
    return {};
  }
  /**
   * Why don't we use a `memo` here to memoize the sub problems? (There will
   * definitely be duplicate sub problems when split a number range.) The reason
   * is that the memoized result will be a node object which has left and right sub
   * tree, we need to traverse the tree to clone each node which will also cost
   * O(n).
   */
  return findUniqueBSTBetween(1, n);
}

// Test
int main() {
  vector<TreeNode*> result1 = findUniqueBST(2);
  cout << "Found " << result1.size() << " unique BSTs for n=2" << endl; // 2
  
  vector<TreeNode*> result2 = findUniqueBST(3);
  cout << "Found " << result2.size() << " unique BSTs for n=3" << endl; // 5
  
  return 0;
}

