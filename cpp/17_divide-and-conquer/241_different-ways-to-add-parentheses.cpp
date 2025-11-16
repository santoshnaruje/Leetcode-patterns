/**
 *
 * Problem:
 * Given an expression containing digits and operations (+, -, *), find all possible
 * ways in which the expression can be evaluated by grouping the numbers and
 * operators using parentheses.
 * Note: duplicate number is allowed in the final result.
 * https://leetcode.com/problems/different-ways-to-add-parentheses/
 *
 * Example 1:
 * Input: "1+2*3"
 * Output: 7, 9
 * Explanation: 1+(2*3) => 7 and (1+2)*3 => 9
 *
 * Example 2:
 * Input: "2*3-4-5"
 * Output: 8, -12, 7, -7, -3
 * Explanation: 2*(3-(4-5)) => 8, 2*(3-4-5) => -12, 2*3-(4-5) => 7, 2*(3-4)-5 => -7,
 * (2*3)-4-5 => -3
 *
 *
 * Time: O(n 2^n) n: the count of the operators
 * Space: O(n 2^n)
 *
 * @param string expression
 * @return vector<int>
 */
#include <vector>
#include <string>
#include <unordered_map>
#include <iostream>

using namespace std;

bool isOperator(char c) {
  return c == '+' || c == '-' || c == '*';
}

vector<int> splitAndCombine(string expression, unordered_map<string, vector<int>>& memo) {
  // use memo to accelerate, after splitting there might be duplicate sub-expressions
  if (memo.find(expression) != memo.end()) {
    return memo[expression];
  }
  vector<int> results;
  /**
   * Use a divide-and-conquer approach, think about adding parentheses to an
   * expression, it can wrap any 2 numbers with an operator, that is to say,
   * we can split the expression into 2 parts for each operator, and do it
   * recursively for the split parts, until there's no operators in the expression,
   * for which we can use `stoi` to get the result.
   *
   * After splitting, each part of the expression can form a array results (if
   * there's no operator in the expression, the result is a one-item array), so
   * we combine these 2 arrays with the split operator, we can get a new combined
   * array, this is all the possible values we can get from the expression.
   */
  for (int i = 0; i < expression.length(); i++) {
    if (isOperator(expression[i])) {
      vector<int> leftResults = splitAndCombine(expression.substr(0, i), memo);
      vector<int> rightResults = splitAndCombine(expression.substr(i + 1), memo);
      for (int j = 0; j < leftResults.size(); j++) {
        for (int k = 0; k < rightResults.size(); k++) {
          int num1 = leftResults[j];
          int num2 = rightResults[k];
          switch (expression[i]) {
            case '+':
              results.push_back(num1 + num2);
              break;
            case '-':
              results.push_back(num1 - num2);
              break;
            case '*':
              results.push_back(num1 * num2);
              break;
          }
        }
      }
    }
  }
  if (results.empty()) {
    memo[expression] = {stoi(expression)};
  } else {
    memo[expression] = results;
  }
  return memo[expression];
}

vector<int> differentWaysToEvaluateExpression(string expression) {
  unordered_map<string, vector<int>> memo;
  return splitAndCombine(expression, memo);
}

// Test
int main() {
  vector<int> result1 = differentWaysToEvaluateExpression("1+2*3");
  for (int val : result1) {
    cout << val << " ";
  }
  cout << endl; // [7, 9]
  
  return 0;
}

