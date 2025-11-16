/**
 *
 * Problem:
 * Given the head of a LinkedList and a number k, reverse every k sized sub-list
 * starting from the head. If, in the end, you are left with a sub-list with less
 * than k elements, don't reverse them.
 * https://leetcode.com/problems/reverse-nodes-in-k-group/
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param ListNode* head
 * @param int k
 * @return ListNode*
 */
#include "_utils.h"
#include <iostream>

using namespace std;

/**
 *
 * Reverse the linked list from node p (inclusive) and node q (exclusive).
 *
 * @param ListNode* p
 * @param ListNode* q
 * @return ListNode*
 */
ListNode* reverse(ListNode* p, ListNode* q) {
  ListNode* prev = nullptr;
  ListNode* current = p;
  while (current != q) {
    ListNode* next = current->next;
    current->next = prev;
    prev = current;
    current = next;
  }
  return prev;
}

ListNode* reverseNodesInKGroup(ListNode* head, int k) {
  // used to store the new head node
  ListNode* newHead = nullptr;
  // O(n)
  ListNode* start = head;
  ListNode* end = head;
  int nodeCount = 0;
  // used to store the end node of the last K group after reversal
  ListNode* endOfLastGroupAfterReversal = nullptr;
  while (end) {
    // O(k)
    while (nodeCount < k && end) {
      end = end->next;
      nodeCount++;
    }

    /**
     * only do reversal between `start` and `end` when `nodeCount === k`
     */
    if (nodeCount == k) {
      // O(k)
      ListNode* newStart = reverse(start, end);
      if (!newHead) {
        newHead = newStart;
      } else {
        // connect last k group's end to the new start
        endOfLastGroupAfterReversal->next = newStart;
      }
      // update variable for next k group
      endOfLastGroupAfterReversal = start;
      start = end;
      nodeCount = 0;
    } else {
      /**
       * This is required because in the `reverse()` below, after reversal
       * the end node's next will be null.
       */
      if (endOfLastGroupAfterReversal) {
        endOfLastGroupAfterReversal->next = start;
      }
    }
  }
  return newHead;
}

/**
 * Do it recursively.
 */
ListNode* reverseNodesInKGroupRecursive(ListNode* head, int k) {
  ListNode* start = head;
  ListNode* end = start;
  for (int i = 0; i < k; i++) {
    if (!end) {
      return start;
    }
    end = end->next;
  }

  ListNode* newHead = reverse(start, end);
  start->next = reverseNodesInKGroupRecursive(end, k);
  return newHead;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7, 8};
  ListNode* head1 = buildLinkedList(arr1);
  ListNode* newHead1 = reverseNodesInKGroup(head1, 3);
  printLinkedList(newHead1); // 3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> 8
  
  vector<int> arr2 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  ListNode* head2 = buildLinkedList(arr2);
  ListNode* newHead2 = reverseNodesInKGroup(head2, 3);
  printLinkedList(newHead2); // 3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 9 -> 8 -> 7
  
  return 0;
}

