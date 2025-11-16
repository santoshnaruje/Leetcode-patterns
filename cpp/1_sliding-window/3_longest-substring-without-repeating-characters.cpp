/**
 *
 * Problem:
 * Given a string, find the length of the longest substring without repeating characters.
 * https://leetcode.com/problems/longest-substring-without-repeating-characters/
 *
 * Example 1:
 * Input: String="aabccbb"
 * Output: 3
 * Explanation: The longest substring without any repeating characters is "abc".
 *
 * Example 2:
 * Input: String="abbbb"
 * Output: 2
 * Explanation: The longest substring without any repeating characters is "ab".
 *
 * Time: O(n) <- O(n + n)
 * Space: O(n) <- map
 *
 * @param string string
 * @return int
 */
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iostream>

using namespace std;

int longestSubstringWithoutRepeatingCharacters(string& string) {
  int windowStart = 0;
  int windowEnd = 0;

  unordered_map<char, int> lastCharIndexMap;
  int maxDistinctStringLength = 0;

  // O(n) -> `windowEnd` will run through all characters in the `string`
  while (windowEnd < string.length()) {
    char endChar = string[windowEnd];
    /**
     * Note:
     *  * a special strategy is used here to move `windowStart` forward, the traditional
     * way (`windowStart++`) still works but this way is more efficient. When the new
     * character to be added is already in the window, we need to shrink the window to make
     * sure it only contains distinct character, so we need to find the position where the
     * previous `endChar` appears, and move `windowStart` to the next position.
     *  * use `max(windowStart, ...)` here because `lastCharIndexMap[endChar]` might not
     * in the current window now.
     */
    if (lastCharIndexMap.find(endChar) != lastCharIndexMap.end()) {
      windowStart = max(windowStart, lastCharIndexMap[endChar] + 1);
    }
    lastCharIndexMap[endChar] = windowEnd;

    windowEnd++;

    // Note: `windowEnd - windowStart` because `windowEnd` is not in window yet
    maxDistinctStringLength = max(
      maxDistinctStringLength,
      windowEnd - windowStart
    );
  }

  return maxDistinctStringLength;
}

// Test
int main() {
  string str1 = "aabccbb";
  cout << longestSubstringWithoutRepeatingCharacters(str1) << endl; // 3
  
  string str2 = "abbbb";
  cout << longestSubstringWithoutRepeatingCharacters(str2) << endl; // 2
  
  return 0;
}

