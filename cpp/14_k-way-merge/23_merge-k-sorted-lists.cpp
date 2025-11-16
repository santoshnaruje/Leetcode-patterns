/**
 *
 * Problem:
 * Given an array of K sorted LinkedLists, merge them into one sorted list.
 * https://leetcode.com/problems/merge-k-sorted-lists/
 *
 * Example 1:
 * Input: L1=[2, 6, 8], L2=[3, 6, 7], L3=[1, 3, 4]
 * Output: [1, 2, 3, 3, 4, 6, 6, 7, 8]
 *
 * Example 2:
 * Input: L1=[5, 8, 9], L2=[1, 7]
 * Output: [1, 5, 7, 8, 9]
 *
 *
 * Note: the naive solution is to keep merging 2 lists until all the lists are
 * merged. Let's assume we have k lists, each list have n/k nodes (n nodes in total).
 * Merging 2 lists cost 2n/k time complexity, then we need to merge this 2n/k nodes
 * list with the next n/k nodes lists, so the cost will be 3n/k. Keep going and the
 * last merge will be (k-1)n/k nodes list with the n/k nodes list, so it will cost
 * n. The total time complexity will be: (2 + ... + k) * n/k = O(k^2 * n/k) = O(nk),
 * while our heap solution only costs O(n log(k)).
 *
 * Time: O(n log(k))
 * Space: k <- for heap
 *
 * @param vector<ListNode*> lists
 * @return ListNode*
 */
#include "_utils.h"
#include <queue>

using namespace std;

struct ListNodeComparator {
  bool operator()(ListNode* a, ListNode* b) {
    return a->val > b->val; // min heap
  }
};

ListNode* mergeKSortedLists(vector<ListNode*>& lists) {
  priority_queue<ListNode*, vector<ListNode*>, ListNodeComparator> minHeap;
  /**
   * Step 1: put the first node in each list into the heap, so the heap peak is
   * guaranteed to be the smallest node in all k lists.
   * Time: O(k log(k))
   */
  for (int i = 0; i < lists.size(); i++) {
    if (lists[i]) {
      minHeap.push(lists[i]);
    }
  }
  // corner case, e.g. `lists` itself is empty, or all the sub lists are empty
  if (minHeap.empty()) {
    return nullptr;
  }
  ListNode* newHeadNode = minHeap.top();
  ListNode* preNode = nullptr;
  /**
   * Step 2: keep popping nodes from the heap, every time we pop one node out, we push
   * the next node of it into the heap. When the node popped out has no next, there
   * won't be new nodes being pushed into the heap, so the heap size will decrease, doing
   * this until the heap is empty.
   * Time: O(n log(k)) -> each node being pushed once and popped once
   */
  while (!minHeap.empty()) {
    ListNode* node = minHeap.top();
    minHeap.pop();
    if (preNode) {
      preNode->next = node;
    }
    if (node->next) {
      minHeap.push(node->next);
    }
    preNode = node;
  }
  return newHeadNode;
}

// Test
int main() {
  vector<int> arr1 = {2, 6, 8};
  vector<int> arr2 = {3, 6, 7};
  vector<int> arr3 = {1, 3, 4};
  ListNode* list1 = buildLinkedList(arr1);
  ListNode* list2 = buildLinkedList(arr2);
  ListNode* list3 = buildLinkedList(arr3);
  vector<ListNode*> lists = {list1, list2, list3};
  ListNode* mergedList1 = mergeKSortedLists(lists);
  printLinkedList(mergedList1); // 1 -> 2 -> 3 -> 3 -> 4 -> 6 -> 6 -> 7 -> 8
  
  return 0;
}

