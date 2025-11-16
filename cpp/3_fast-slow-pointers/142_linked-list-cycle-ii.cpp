/**
 *
 * Problem:
 * Given the head of a Singly LinkedList that contains a cycle, write a function to
 * find the starting node of the cycle.
 * https://leetcode.com/problems/linked-list-cycle-ii/
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param ListNode* head
 * @return ListNode*
 */
#include "_utils.h"
#include <iostream>

using namespace std;

ListNode* findCycleStartInLinkedList(ListNode* head) {
  ListNode* slowPointer = head;
  ListNode* fastPointer = head;

  bool hasCycle = false;
  while (fastPointer && fastPointer->next) {
    slowPointer = slowPointer->next;
    fastPointer = fastPointer->next->next;
    if (slowPointer == fastPointer) {
      hasCycle = true;
      break;
    }
  }
  if (!hasCycle) {
    return nullptr;
  }
  /**
   * Consider the linked list as this:
   * head   (k1)   start of cycle
   *    o----------o-------o----
   *               |  (k2) meet |
   *                ------------
   *
   * slowPointerPath: slow = k1 (between "head" and "start of cycle") + k2 (between
   * "start of cycle" and "meet point")
   * fastPointerPath: fast = k1 + 2 * k2 + (cycle length - k2) = k1 + k2 + cycle length
   *
   * While at the same time, we have fast = 2(k1 + k2), so we can deduce:
   * cycle length = k1 + k2, so the distance between "meet point" and "start of cycle"
   * is also k1 (cycle length - k2).
   *
   * Then what we need to do is just put pointer1 at "head", put pointer2 at the meet
   * point (`slow`), they will meet after they both finish k1 steps, which is exactly
   * the "start of cycle".
   */
  ListNode* pointer1 = head;
  ListNode* pointer2 = slowPointer;
  while (pointer1 != pointer2) {
    pointer1 = pointer1->next;
    pointer2 = pointer2->next;
  }
  return pointer1;
}

// Test
int main() {
  vector<int> arr = {1, 2, 3, 4, 5, 6};
  ListNode* head = buildLinkedList(arr);

  head->next->next->next->next->next->next = head->next->next;
  cout << findCycleStartInLinkedList(head)->val << endl; // 3

  head->next->next->next->next->next->next = head->next->next->next;
  cout << findCycleStartInLinkedList(head)->val << endl; // 4

  head->next->next->next->next->next->next = head;
  cout << findCycleStartInLinkedList(head)->val << endl; // 1
  
  return 0;
}

