
#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

/*
find a '[' -> parseNumber a -> if it is something else -> illegal
                            -> if it is 0 ~ 9 -> next token -> if it is ']' -> {a, a}
                                                            -> if it is ' ' or '' -> illegal
                                                            -> if it is '-' -> parseNumber b
*/

class Solution1 {
private:
    bool parseNumber(const std::string& text, int& j, int& num) {
        const int n = text.size();

        if (j < 0 || j >= n || text[j] < '0' || text[j] > '9') {
            return false;
        }

        while (j < n && text[j] >= '0' && text[j] <= '9') {
            num = num * 10 + (text[j] - '0');
            ++j;
        }
        
        return num > 0;
    }

public: 
    std::vector<std::pair<int, int>> parseCitations(const std::string& text) {
        const int n = text.size();

        std::vector<std::pair<int, int>> res;

        for (int i = 0; i < n; ++i) {
            if (text[i] != '[') {
                continue;
            }

            int j = i + 1;
            int a = 0;
            int b = 0;

            if (!parseNumber(text, j, a)) {
                continue;
            }

            // case 1: [a]
            if (text[j] == ']') {
                res.push_back({a, a});
                i = j;
                continue;
            }

            // case 2: [a-b]
            if (text[j] == '-') {
                ++j;

                if (!parseNumber(text, j, b)) {
                    continue;
                }

                if (b < a) {
                    continue;
                }

                if (j < n && text[j] == ']') {
                    res.push_back({a, b});
                    i = j;
                }
            }
        }

        return res;
    }
};

class Solution {
private:
    bool parseNumber(const string& text, int& j, int& num) {
        const int n = text.size();
        num = 0;

        // Must start with a digit
        if (j >= n || text[j] < '0' || text[j] > '9') {
            return false;
        }

        while (j < n && text[j] >= '0' && text[j] <= '9') {
            num = num * 10 + (text[j] - '0');
            ++j;

            if (num > 1000000) {
                return false;
            }
        }

        return num > 0;
    }

public:
    vector<pair<int, int>> parseCitations(const string& text) {
        const int n = text.size();

        std::vector<std::pair<int, int>> res;

        for (int i = 0; i < n; ++i) {
            if (text[i] != '[') {
                continue;
            }

            int j = i + 1;
            int a = 0;
            int b = 0;

            // Parse the first number
            if (!parseNumber(text, j, a)) {
                continue;
            }

            if (j >= n) {
                continue;
            }

            // Case 1: [a]
            if (text[j] == ']') {
                res.push_back({a, a});
                i = j;
                continue;
            }

            // Case 2: [a-b]
            if (text[j] == '-') {
                ++j;

                if (!parseNumber(text, j, b)) {
                    continue;
                }

                if (j < n && text[j] == ']' && a <= b) {
                    res.push_back({a, b});
                    i = j;
                }
            }
        }

        return res;
    }
};

// Print intervals
void printIntervals(const vector<pair<int, int>>& intervals) {
    cout << "{";

    for (int i = 0; i < intervals.size(); ++i) {
        if (i > 0) {
            cout << ", ";
        }

        cout << "{" << intervals[i].first
             << "," << intervals[i].second << "}";
    }

    cout << "}";
}

int main() {
    Solution1 solution;

    struct TestCase {
        string text;
        vector<pair<int, int>> expected;
    };

    vector<TestCase> testCases = {
        // 1. Basic example
        {
            "Deep nets [1], see also [2-5].",
            {{1,1}, {2,5}}
        },

        // 2. Mixed valid and invalid citations
        {
            "bad [], [x], [3-], [7-4], [ 8 ], ok [10] and [[11]]",
            {{10,10}, {11,11}}
        },

        // 3. Empty string
        {"", {}},

        // 4. No citations
        {"Hello world", {}},

        // 5. Single citation
        {"[1]", {{1,1}}},

        // 6. Single range
        {"[2-5]", {{2,5}}},

        // 7. Equal start and end
        {"[3-3]", {{3,3}}},

        // 8. Consecutive citations
        {"[1][2][3-5]", {{1,1}, {2,2}, {3,5}}},

        // 9. Invalid range
        {"[7-4]", {}},

        // 10. Zero is not positive
        {"[0] [0-5] [1-0]", {}},

        // 11. Negative numbers
        {"[-1] [-2-5] [1--3]", {}},

        // 12. Spaces inside brackets
        {"[ 8 ] [1- 3] [1 -3] [5 ]", {}},

        // 13. Missing numbers
        {"[] [-] [3-] [-5]", {}},

        // 14. Unclosed brackets
        {"[123 [4-5", {}},

        // 15. Nested brackets
        {"[[11]] [[[12-15]]]", {{11,11}, {12,15}}},

        // 16. Invalid outer citation, valid inner citation
        {"[123[45]] [1-[2-3]]", {{45,45}, {2,3}}},

        // 17. Invalid characters
        {"[abc] [1a] [1,2] [1-2-3]", {}},

        // 18. Preserve original order and duplicates
        {"[5] [2-3] [1] [5]", {{5,5}, {2,3}, {1,1}, {5,5}}},

        // 19. Maximum allowed number
        {"[1000000] [1-1000000]", {{1000000,1000000}, {1,1000000}}},

        // 20. Leading zeros
        {"[001] [002-005] [000]", {{1,1}, {2,5}}}
    };

    int passed = 0;

    for (int i = 0; i < testCases.size(); ++i) {
        const auto& testCase = testCases[i];

        auto actual = solution.parseCitations(testCase.text);

        bool success = actual == testCase.expected;

        if (success) {
            ++passed;
        }

        cout << "Test Case " << i + 1
             << ": " << (success ? "PASS" : "FAIL") << endl;

        cout << "Input:    \"" << testCase.text << "\"" << endl;

        cout << "Expected: ";
        printIntervals(testCase.expected);
        cout << endl;

        cout << "Actual:   ";
        printIntervals(actual);
        cout << endl;

        cout << "--------------------------------" << endl;
    }

    cout << "Total: " << passed << "/"
         << testCases.size() << " passed." << endl;

    return 0;
}
