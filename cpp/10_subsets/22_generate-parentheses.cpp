/**
 *
 * Problem:
 * For a given number N, write a function to generate all combination of 'N' pairs
 * of balanced parentheses.
 * https://leetcode.com/problems/generate-parentheses/
 *
 * Example 1:
 * Input: N=2
 * Output: (()), ()()
 *
 * Example 2:
 * Input: N=3
 * Output: ((())), (()()), (())(), ()(()), ()()()
 *
 *
 * Time: O(n 2^n)
 * Space: O(n 2^n) <- result
 *
 * @param int num
 * @return vector<string>
 */
#include <vector>
#include <string>
#include <iostream>

using namespace std;

void backtrack(int num, string& curList, int openCount, int closeCount, vector<string>& result) {
  if (curList.length() == 2 * num) {
    // O(n) to copy string
    result.push_back(curList);
    return;
  }
  /**
   * When we construct the `choices` array (see README), we need to consider
   * the valid options based on the current `openCount` (count of `(`) and
   * `closeCount` (count of `)`):
   *  1. if `openCount < num`, we can still append `(`, because the maximum
   * `(` can not exceed `num`.
   *  2. if `closeCount < openCount`, we can still append `)`, because the
   * maximum `)` in any time can't exceed `(`, otherwise it won't be valid
   *
   * Rough time estimation: every position we have 2 choices, so it would be
   * 2^(2n) -> O(2^n)
   */
  if (openCount < num) {
    curList.push_back('(');
    backtrack(num, curList, openCount + 1, closeCount, result);
    curList.pop_back();
  }
  if (closeCount < openCount) {
    curList.push_back(')');
    backtrack(num, curList, openCount, closeCount + 1, result);
    curList.pop_back();
  }
}

vector<string> generateParentheses(int num) {
  vector<string> parentheses;
  string curList = "(";
  backtrack(num, curList, 1, 0, parentheses);
  return parentheses;
}

// Test
int main() {
  vector<string> result1 = generateParentheses(2);
  for (string& s : result1) {
    cout << s << " ";
  }
  cout << endl;
  // [ '(())', '()()' ]
  
  vector<string> result2 = generateParentheses(3);
  for (string& s : result2) {
    cout << s << " ";
  }
  cout << endl;
  // [ '((()))', '(()())', '(())()', '()(())', '()()()' ]
  
  return 0;
}

