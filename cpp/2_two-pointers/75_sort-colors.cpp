/**
 *
 * Problem:
 * Given an array containing 0s, 1s and 2s, sort the array in-place. You should treat
 * numbers of the array as objects, hence, we can't count 0s, 1s, and 2s to recreate the
 * array. The flag of the Netherlands consists of three colors: red, white and blue; and
 * since our input array also consists of three different numbers that is why it is also
 * called Dutch National Flag problem.
 * https://leetcode.com/problems/sort-colors/
 *
 * Example 1:
 * Input: [1, 0, 2, 1, 0]
 * Output: [0 0 1 1 2]
 *
 * Example 2:
 * Input: [2, 2, 0, 1, 2, 0]
 * Output: [0 0 1 2 2 2]
 *
 * Time: O(n)
 * Space: O(1)
 *
 * @param vector<int> colorArray
 * @return vector<int>
 */
#include <vector>
#include <iostream>

using namespace std;

void swap(vector<int>& array, int i, int j) {
  int temp = array[i];
  array[i] = array[j];
  array[j] = temp;
}

vector<int> sortColors(vector<int>& colorArray) {
  // pointer 1: next available index for 0
  int nextIndexForZero = 0;
  // pointer 2: next available index for 2
  int nextIndexForTwo = colorArray.size() - 1;
  /**
   * The target is to make sure:
   * [0, nextIndexForZero] => 0
   * (nextIndexForZero, nextIndexForTwo) => 1
   * [nextIndexForTwo, ...] => 2
   * By default, we consider all numbers occupied 1's position, the the loop variable i
   * here is correct if its value is 1.
   */
  int i = 0;
  while (i <= nextIndexForTwo) {
    if (colorArray[i] == 0) {
      /**
       * For 0, swap it to the next available index, then it's safe to do `i++` because
       * we have (i >= nextIndexForZero), the number on `nextIndexForZero` is processed
       * in the previous loop already, so it can't be 2.
       */
      swap(colorArray, i, nextIndexForZero);
      nextIndexForZero++;
      i++;
    } else if (colorArray[i] == 2) {
      /**
       * For 2, swap it to the next available index, then we shouldn't do `i++` because
       * the number on `nextIndexForTwo` is not processed, can be 0 possibly.
       */
      swap(colorArray, i, nextIndexForTwo);
      nextIndexForTwo--;
    } else {
      /**
       * For 1, since 1 should be in the position of [nextIndexForZero, nextIndexForTwo],
       * we already know (i >= nextIndexForZero) above and the while loop will enforce
       * (i <= nextIndexForTow), so it's okay to do `i++` without any swapping.
       */
      i++;
    }
  }

  return colorArray;
}

// Test
int main() {
  vector<int> arr1 = {1, 0, 2, 1, 0};
  vector<int> result1 = sortColors(arr1);
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // 0 0 1 1 2
  
  vector<int> arr2 = {2, 2, 0, 1, 2, 0};
  vector<int> result2 = sortColors(arr2);
  for (int val : result2) {
    cout << val << " ";
  }
  cout << endl; // 0 0 1 2 2 2
  
  return 0;
}

