/**
 *
 * Problem:
 * We are given an array containing positive and negative numbers. Suppose the array
 * contains a number M at a particular index. Now, if M is positive we will move
 * forward M indices and if M is negative move backwards M indices. You should
 * assume that the array is circular which means two things:
 *  1. If, while moving forward, we reach the end of the array, we will jump to the
 * first element to continue the movement.
 *  2. If, while moving backward, we reach the beginning of the array, we will jump
 * to the last element to continue the movement.
 *
 * Write a method to determine if the array has a cycle. The cycle should have more
 * than one element and should follow one direction which means the cycle should not
 * contain both forward and backward movements.
 * https://leetcode.com/problems/circular-array-loop/
 *
 * Example 1:
 * Input: [1, 2, -1, 2, 2]
 * Output: true
 * Explanation: The array has a cycle among indices: 0 -> 1 -> 3 -> 0
 *
 * Example 2:
 * Input: [2, 2, -1, 2]
 * Output: true
 * Explanation: The array has a cycle among indices: 1 -> 3 -> 1
 *
 * Time: O(n^2)
 * Space: O(1)
 *
 * @param vector<int> array
 * @return bool
 */
#include <vector>
#include <iostream>

using namespace std;

int getNextIndex(vector<int>& array, int currentIndex) {
  int step = array[currentIndex];
  int nextIndex = currentIndex + step;
  if (nextIndex < 0) {
    nextIndex = (nextIndex % (int)array.size()) + array.size();
  } else if (nextIndex >= (int)array.size()) {
    nextIndex = nextIndex % array.size();
  }
  return nextIndex;
}

bool hasLoopInCircularArray(vector<int>& array) {
  // return false directly for empty array or single number array
  if (array.size() <= 1) {
    return false;
  }
  // every number can be the start of the cycle, try to find a cycle below
  for (int i = 0; i < (int)array.size(); i++) {
    // 0 definitely is not the start of the cycle
    if (array[i] == 0) {
      continue;
    }

    int slowIndex = i;
    int fastIndex = i;

    while (true) {
      /**
       * Just the traditional slow/fast pointer approach, the only difference here
       * is that we need to check if the direction is consistent, e.g. we can not
       * do "forward" first and then "backward", or vice versa. So here we check the
       * current direction (`array[i]`) and next direction (`array[slowIndex]` or
       * `array[fastIndex]`), if they have different sign symbol (product < 0), then
       * the direction is different.
       */
      slowIndex = getNextIndex(array, slowIndex);
      // direction is not consistent, `i` can't be start of the cycle
      if (array[slowIndex] * array[i] < 0) {
        break;
      }
      fastIndex = getNextIndex(array, fastIndex);
      // direction is not consistent, `i` can't be start of the cycle
      if (array[fastIndex] * array[i] < 0) {
        break;
      }
      fastIndex = getNextIndex(array, fastIndex);
      // direction is not consistent, `i` can't be start of the cycle
      if (array[fastIndex] * array[i] < 0) {
        break;
      }
      if (slowIndex == fastIndex) {
        /**
         * Even if a cycle is found, we need to make sure the cycle length
         * is larger than one, consider this example [-1, 2]
         */
        if (slowIndex == getNextIndex(array, slowIndex)) {
          break;
        }
        return true;
      }
    }
  }
  return false;
}

// Test
int main() {
  vector<int> arr1 = {1, 2, -1, 2, 2};
  cout << (hasLoopInCircularArray(arr1) ? "true" : "false") << endl; // true
  
  vector<int> arr2 = {2, 2, -1, 2};
  cout << (hasLoopInCircularArray(arr2) ? "true" : "false") << endl; // true
  
  vector<int> arr3 = {2, 1, -1, -2};
  cout << (hasLoopInCircularArray(arr3) ? "true" : "false") << endl; // false
  
  return 0;
}

