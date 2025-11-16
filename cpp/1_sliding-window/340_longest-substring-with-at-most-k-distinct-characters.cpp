/**
 *
 * Problem:
 * Given a string, find the length of the longest substring in it with no more than
 * K distinct characters.
 * https://leetcode.com/problems/longest-substring-with-at-most-k-distinct-characters/
 *
 * Example 1:
 * Input: String="araaci", K=2
 * Output: 4
 * Explanation: The longest substring with no more than '2' distinct characters is "araa".
 *
 * Example 2:
 * Input: String="araaci", K=1
 * Output: 2
 * Explanation: The longest substring with no more than '1' distinct characters is "aa".
 *
 * Time: O(n) <- O(n + n)
 * Space: O(n) <- map
 *
 * @param string string
 * @param int k
 * @return int
 */
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iostream>

using namespace std;

int LongestSubstringWithAtMostKDistinctCharacters(string& string, int k) {
  int windowStart = 0;
  int windowEnd = 0;

  int maxDistinctStringLength = 0;
  unordered_map<char, int> charCountMapInWindow;

  // O(n) -> `windowEnd` run through all characters in the `string`
  while (windowEnd < string.length()) {
    char endChar = string[windowEnd];
    // Aggregation is the count for distinct character in the window
    charCountMapInWindow[endChar]++;
    windowEnd++;

    /**
     * Keep shrinking the window if the distinct characters in the window (key length of
     * `charCountMapInWindow`) is larger than k.
     *
     * Note:
     *  * O(n) in total -> `windowStart` run through all characters in the `string` for all
     * the outer loops
     */
    while (charCountMapInWindow.size() > k) {
      char startChar = string[windowStart];
      charCountMapInWindow[startChar]--;
      if (charCountMapInWindow[startChar] == 0) {
        charCountMapInWindow.erase(startChar);
      }
      windowStart++;
    }

    /**
     * Even the `charCountMapInWindow` key length is less than `k` (which means we can't get
     * k characters), we still need to return the result.
     *
     * Note: `windowEnd - windowStart` because `windowEnd` is not in window yet
     */
    maxDistinctStringLength = max(
      maxDistinctStringLength,
      windowEnd - windowStart
    );
  }

  return maxDistinctStringLength;
}

// Test
int main() {
  string str1 = "araaci";
  cout << LongestSubstringWithAtMostKDistinctCharacters(str1, 2) << endl; // 4
  
  string str2 = "araaci";
  cout << LongestSubstringWithAtMostKDistinctCharacters(str2, 1) << endl; // 2
  
  return 0;
}

