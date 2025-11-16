/**
 *
 * Problem:
 * Given the head of a LinkedList and a number k, reverse every alternating k
 * sized sub-list starting from the head. If, in the end, you are left with a
 * sub-list with less than k elements, reverse it too.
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

ListNode* reverseAlternateKNodes(ListNode* head, int k) {
  ListNode* newHead = nullptr;
  ListNode* current = head;
  ListNode* prev = nullptr;
  while (current) {
    ListNode* endOfLastGroupAfterReversal = prev;
    ListNode* startOfCurrentGroup = current;
    int nodeCount = 1;
    while (current && nodeCount <= k) {
      ListNode* next = current->next;
      current->next = prev;
      prev = current;
      current = next;
      nodeCount++;
    }
    startOfCurrentGroup->next = current;
    if (!endOfLastGroupAfterReversal) {
      newHead = prev;
    } else {
      endOfLastGroupAfterReversal->next = prev;
    }

    /**
     * The above section is exactly the same as 25_reverse-nodes-in-k-group,
     * the only difference is we don't need to update `prev` because that will
     * be updated below: the next k nodes doesn't need to be reversed.
     */
    while (current && nodeCount <= 2 * k) {
      prev = current;
      current = current->next;
      nodeCount++;
    }
  }
  return newHead;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, 3, 4, 5, 6, 7, 8};
  ListNode* head1 = buildLinkedList(arr1);
  ListNode* newHead1 = reverseAlternateKNodes(head1, 3);
  printLinkedList(newHead1); // 3 -> 2 -> 1 -> 4 -> 5 -> 6 -> 8 -> 7

  vector<int> arr2 = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  ListNode* head2 = buildLinkedList(arr2);
  ListNode* newHead2 = reverseAlternateKNodes(head2, 2);
  printLinkedList(newHead2); // 2 -> 1 -> 3 -> 4 -> 6 -> 5 -> 7 -> 8 -> 9
  
  return 0;
}

