/**
 *
 * Problem:
 * Given an array of characters where each character represents a fruit tree, you are given
 * two baskets and your goal is to put maximum number of fruits in each basket. The only
 * restriction is that each basket can have only one type of fruit.
 * https://leetcode.com/problems/fruit-into-baskets/
 *
 * Example 1:
 * Input: Fruit=['A', 'B', 'C', 'A', 'C']
 * Output: 3
 * Explanation: We can put 2 'C' in one basket and one 'A' in the other from the subarray
 * ['C', 'A', 'C']
 *
 * Example 2:
 * Input: Fruit=['A', 'B', 'C', 'B', 'B', 'C']
 * Output: 5
 * Explanation: We can put 3 'B' in one basket and two 'C' in the other basket. This can be
 * done if we start with the second letter: ['B', 'C', 'B', 'B', 'C']
 *
 * Time: O(n) <- O(n + n)
 * Space: O(n) <- map
 *
 * @param vector<char> fruitTrees
 * @return int
 */
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <iostream>

using namespace std;

int fruitIntoBaskets(vector<char>& fruitTrees) {
  int buckets = 2;

  int windowStart = 0;
  int windowEnd = 0;

  unordered_map<char, int> fruitTypeCountMapInWindow;
  int maxFruitCount = 0;

  // O(n) -> `windowEnd` run through all fruit types in the `fruitTrees`
  while (windowEnd < fruitTrees.size()) {
    char endFruitType = fruitTrees[windowEnd];
    // Aggregation is the count for each fruit type in the window
    fruitTypeCountMapInWindow[endFruitType]++;
    windowEnd++;

    /**
     * Keep shrinking the window if the fruit type in the window (key length of
     * `fruitTypeCountMapInWindow`) is larger than k.
     *
     * Note:
     *  * O(n) in total -> `windowStart` run through all fruits in the `fruitTrees` for all
     * the outer loops
     */
    while (fruitTypeCountMapInWindow.size() > buckets) {
      char startFruitType = fruitTrees[windowStart];
      fruitTypeCountMapInWindow[startFruitType]--;
      if (fruitTypeCountMapInWindow[startFruitType] == 0) {
        fruitTypeCountMapInWindow.erase(startFruitType);
      }
      windowStart++;
    }
    /**
     * Even the `fruitTypeCountMapInWindow` key length is less than `buckets`, we still need
     * to return the result, because bucket might not be used
     *
     * Note: `windowEnd - windowStart` because `windowEnd` is not in window yet
     */
    maxFruitCount = max(maxFruitCount, windowEnd - windowStart);
  }

  return maxFruitCount;
}

// Test
int main() {
  vector<char> fruits1 = {'A', 'B', 'C', 'A', 'C'};
  cout << fruitIntoBaskets(fruits1) << endl; // 3
  
  vector<char> fruits2 = {'A', 'B', 'C', 'B', 'B', 'C'};
  cout << fruitIntoBaskets(fruits2) << endl; // 5
  
  return 0;
}

