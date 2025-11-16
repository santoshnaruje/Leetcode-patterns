/**
 *
 * Problem:
 * Given a string and a number K, find if the string can be rearranged such that the
 * same characters are at least K distance apart from each other.
 * https://leetcode.com/problems/rearrange-string-k-distance-apart/ (subscription)
 *
 * Example 1:
 * Input: "mmpp", K=2
 * Output: "mpmp" or "pmpm"
 * Explanation: All same characters are 2 distance apart.
 *
 * Example 2:
 * Input: "Programming", K=3
 * Output: "rgmPrgmiano" or "gmringmrPoa" or "gmrPagimnor" and a few more
 * Explanation: All same characters are 3 distance apart.
 *
 *
 * Time: O(n log(n))
 * Space: O(n)
 *
 * @param string str
 * @param int k
 * @return string
 */
#include <string>
#include <queue>
#include <unordered_map>
#include <iostream>

using namespace std;

string rearrangeStringWithKDistanceApart(string str, int k) {
  unordered_map<char, int> freqMap;
  // O(n)
  for (char c : str) {
    freqMap[c]++;
  }
  
  auto cmp = [&freqMap](char a, char b) {
    return freqMap[a] < freqMap[b]; // max heap by frequency
  };
  priority_queue<char, vector<char>, decltype(cmp)> maxHeap(cmp);
  // O(m log(m)) m: unique character count
  for (auto& entry : freqMap) {
    maxHeap.push(entry.first);
  }
  /**
   * The same idea as problem 767_reorganize-string (which we can treat it like `k = 2`).
   * Since k can be any number, so instead of maintaining `preChar` as a single character,
   * we should make it as an array. Because for problem 767, we can follow "pop twice and
   * push back one" approach to make sure no same characters next to each other, for this
   * problem, we need to do "pop k times and push back one", so there will be multiple
   * `preChar` before we can push them back.
   */
  string result;
  vector<char> preChars;
  // O(n log(m)) every character being pop() once and push() once
  while (!maxHeap.empty()) {
    char c = maxHeap.top();
    maxHeap.pop();
    result += c;
    freqMap[c]--;
    preChars.push_back(c);

    /**
     * Only push back when there's already k characters in the `preChars` array,
     * e.g. `preChars = [a, b, c]` and `k = 3`, at this moment we can push
     * "a" back to the heap, because even "a" gets pop() immediately at next loop,
     * in the result array it will be separated by the previous "a" by "bc".
     * Note1: k = 3 means the same character needs to be separated by other
     * 2 (e.g. k - 1) characters.
     * Note2: k can be 0, hence `>= k` here.
     */
    if (preChars.size() >= k) {
      char preChar = preChars[0];
      preChars.erase(preChars.begin());
      if (freqMap[preChar] > 0) {
        maxHeap.push(preChar);
      }
    }
  }
  if (result.length() == str.length()) {
    return result;
  }
  return "";
}

// Test
int main() {
  cout << rearrangeStringWithKDistanceApart("mmpp", 2) << endl; // 'mpmp'
  cout << rearrangeStringWithKDistanceApart("programming", 3) << endl; // 'rgmorgmapin'
  cout << rearrangeStringWithKDistanceApart("aappa", 3) << endl; // ''
  
  return 0;
}

