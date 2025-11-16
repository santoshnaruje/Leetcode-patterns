/**
 *
 * Problem:
 * Given a string and a pattern, find the smallest substring in the given string which has
 * all the characters of the given pattern.
 * https://leetcode.com/problems/minimum-window-substring/
 *
 * Example 1:
 * Input: String="aabdec", Pattern="abc"
 * Output: "abdec"
 * Explanation: The smallest substring having all characters of the pattern is "abdec"
 *
 * Example 2:
 * Input: String="abdbca", Pattern="abc"
 * Output: "bca"
 * Explanation: The smallest substring having all characters of the pattern is "bca".
 *
 * Time: O(n) <- O(m + n + n + n)
 * Space: O(m) <- map
 *
 * @param string string
 * @param string pattern
 * @return string
 */
#include <string>
#include <unordered_map>
#include <iostream>
#include <climits>

using namespace std;

string minimumWindowSubstring(string& string, string& pattern) {
  unordered_map<char, int> charCountMapInPattern;
  // O(m)
  for (int i = 0; i < pattern.length(); i++) {
    charCountMapInPattern[pattern[i]]++;
  }
  int expectedMatchCount = charCountMapInPattern.size();

  int windowStart = 0;
  int windowEnd = 0;

  int matchedCharCount = 0;
  int minWindowLength = string.length() + 1;
  int minWindowStart;

  // O(n) `windowEnd` run through all the characters in the `string`
  while (windowEnd < string.length()) {
    char endChar = string[windowEnd];
    windowEnd++;
    if (charCountMapInPattern.find(endChar) != charCountMapInPattern.end()) {
      charCountMapInPattern[endChar]--;
      if (charCountMapInPattern[endChar] == 0) {
        matchedCharCount++;
      }
    }

    /**
     * Keep shrinking the window if the substring in the window can cover the pattern,
     * during shrinking, we try to find the minimum length of the substring.
     *
     * O(n) in total -> `windowStart` run through all the characters in the `string` for
     * all the outer loop
     */
    while (matchedCharCount == expectedMatchCount) {
      if (windowEnd - windowStart < minWindowLength) {
        minWindowLength = windowEnd - windowStart;
        minWindowStart = windowStart;
      }

      char startChar = string[windowStart];
      windowStart++;
      if (charCountMapInPattern.find(startChar) != charCountMapInPattern.end()) {
        if (charCountMapInPattern[startChar] == 0) {
          matchedCharCount--;
        }
        charCountMapInPattern[startChar]++;
      }
    }
  }

  if (minWindowLength == string.length() + 1) {
    return "";
  }

  // O(n)
  return string.substr(minWindowStart, minWindowLength);
}

// Test
int main() {
  string str1 = "aabdec";
  string pattern1 = "abc";
  cout << minimumWindowSubstring(str1, pattern1) << endl; // 'abdec'
  
  string str2 = "abdbca";
  string pattern2 = "abc";
  cout << minimumWindowSubstring(str2, pattern2) << endl; // 'bca'
  
  return 0;
}

