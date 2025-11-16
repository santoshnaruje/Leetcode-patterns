/**
 *
 * Problem:
 * Given a string, find all of its permutations preserving the character sequence but
 * changing case.
 * https://leetcode.com/problems/letter-case-permutation/
 *
 * Example 1:
 * Input: "ad52"
 * Output: "ad52", "Ad52", "aD52", "AD52"
 *
 * Example 2:
 * Input: "ab7c"
 * Output: "ab7c", "Ab7c", "aB7c", "AB7c", "ab7C", "Ab7C", "aB7C", "AB7C"
 *
 *
 * Time: O(n 2^n)
 * Space: O(n 2^n) <- result
 *
 * @param string str
 * @return vector<string>
 */
#include <vector>
#include <string>
#include <cctype>
#include <iostream>

using namespace std;

bool isNumber(char c) {
  return c >= '0' && c <= '9';
}

void backtrack(string& str, int curIndex, string& curList, vector<string>& result) {
  if (curList.length() == str.length()) {
    // O(n) to copy string
    result.push_back(curList);
    return;
  }

  char curChar = str[curIndex];
  /**
   * Still the same backtrack approach here, the difference is here for each index,
   * we only have 2 choices at most: lowercase and uppercase, for non-string index,
   * there is only one choice. So we construct the choices array first here and loop
   * through it.
   *
   * Time: O(2^n) cause for each index, there's at most 2 choices.
   */
  vector<char> choices = {curChar};
  if (!isNumber(curChar)) {
    choices = {tolower(curChar), toupper(curChar)};
  }
  for (int i = 0; i < choices.size(); i++) {
    curList.push_back(choices[i]);
    backtrack(str, curIndex + 1, curList, result);
    curList.pop_back();
  }
}

vector<string> findLetterCaseStringPermutation(string& str) {
  vector<string> permutations;
  string curList;
  backtrack(str, 0, curList, permutations);
  return permutations;
}

// Test
int main() {
  string str1 = "ad52";
  vector<string> result1 = findLetterCaseStringPermutation(str1);
  for (string& s : result1) {
    cout << s << " ";
  }
  cout << endl;
  // ['ad52', 'Ad52', 'aD52', 'AD52']
  
  string str2 = "ab7c";
  vector<string> result2 = findLetterCaseStringPermutation(str2);
  for (string& s : result2) {
    cout << s << " ";
  }
  cout << endl;
  // ['ab7c', 'Ab7c', 'aB7c', 'AB7c', 'ab7C', 'Ab7C', 'aB7C', 'AB7C']
  
  return 0;
}

