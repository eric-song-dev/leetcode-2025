#include <algorithm>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

using std::string;
using std::vector;

class Solution {
private:
    // Precompute character frequencies
    vector<int> getFrequency(const string& word) {
        std::vector<int> freq(26, 0);

        for (const auto ch : word) {
            ++freq[ch - 'a'];
        }

        return freq;
    }

    // Part 3: Calculate Jaccard similarity
    long double getSimilarity(
        const vector<int>& freqA,
        const vector<int>& freqB
    ) {
        int intersection = 0;
        int unionCount = 0;

        for (int i = 0; i < 26; ++i) {
            intersection += std::min(freqA[i], freqB[i]);
            unionCount += std::max(freqA[i], freqB[i]);
        }

        if (unionCount == 0) {
            return 1.0L;
        }

        return static_cast<long double>(intersection)
            / unionCount;
    }

    // Part 1: Select by minimum maximum-character proportion
    vector<int> selectByFrequency(
        const vector<string>& words,
        const vector<vector<int>>& frequencies
    ) {
        std::vector<int> selected;

        int bestCount = 1;
        int bestLength = 1;

        for (int i = 0; i < words.size(); ++i) {
            int count = *std::max_element(
                frequencies[i].begin(),
                frequencies[i].end()
            );

            int length = words[i].size();

            // Cross multiplication to avoid floating-point errors
            int lhs = count * bestLength;
            int rhs = bestCount * length;

            if (lhs < rhs) {
                selected.clear();
                selected.push_back(i);

                bestCount = count;
                bestLength = length;
            } else if (lhs == rhs) {
                selected.push_back(i);
            }
        }

        return selected;
    }

    // Part 2: Select by minimum average Jaccard similarity
    vector<int> selectByJaccard(
        const vector<vector<int>>& frequencies
    ) {
        const int n = frequencies.size();

        std::vector<long double> similaritySum(n, 0.0L);

        // Compute each pair only once
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                auto similarity = getSimilarity(
                    frequencies[i], frequencies[j]
                );

                similaritySum[i] += similarity;
                similaritySum[j] += similarity;
            }
        }

        // All averages have the same denominator,
        // so comparing sums is sufficient.
        auto minSum = *std::min_element(
            similaritySum.begin(),
            similaritySum.end()
        );

        std::vector<int> selected;
        constexpr long double EPS = 1e-12L;

        for (int i = 0; i < n; ++i) {
            if (std::abs(similaritySum[i] - minSum) < EPS) {
                selected.push_back(i);
            }
        }

        return selected;
    }

    // Shared logic: Collect exclusive characters
    string collectCharacters(
        const vector<string>& words,
        const vector<int>& selected
    ) {
        const int n = words.size();

        std::vector<bool> isSelected(n, false);

        for (const auto index : selected) {
            isSelected[index] = true;
        }

        // Mark characters appearing in unselected strings
        std::vector<bool> excluded(26, false);

        for (int i = 0; i < n; ++i) {
            if (isSelected[i]) {
                continue;
            }

            for (const auto ch : words[i]) {
                excluded[ch - 'a'] = true;
            }
        }

        // Collect exclusive characters in original order
        std::string res;

        for (const auto index : selected) {
            for (const auto ch : words[index]) {
                if (!excluded[ch - 'a']) {
                    res.push_back(ch);
                }
            }
        }

        return res;
    }

public:
    // Part 3: Public interface
    double similarity(const string& a, const string& b) {
        return static_cast<double>(
            getSimilarity(
                getFrequency(a),
                getFrequency(b)
            )
        );
    }

    // Part 1 & Part 2: Main interface
    string pickCharacters(
        const vector<string>& words,
        bool useJaccard
    ) {
        // Edge case
        if (words.empty()) {
            return "";
        }

        // Precompute frequencies for all strings
        std::vector<std::vector<int>> frequencies;

        frequencies.reserve(words.size());

        for (const auto& word : words) {
            frequencies.push_back(getFrequency(word));
        }

        // Select strings using the specified metric
        std::vector<int> selected;

        if (useJaccard) {
            selected = selectByJaccard(frequencies);
        } else {
            selected = selectByFrequency(words, frequencies);
        }

        return collectCharacters(words, selected);
    }
};

int main() {
    Solution solution;
    int passed = 0;
    int total = 0;

    auto testPick = [&](const vector<string>& words,
                        bool useJaccard,
                        const string& expected) {
        const auto actual = solution.pickCharacters(words, useJaccard);
        const bool ok = actual == expected;
        ++total;
        passed += ok;

        std::cout << (ok ? "[PASS] " : "[FAIL] ") << "words = [";
        for (std::size_t i = 0; i < words.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << std::quoted(words[i]);
        }
        std::cout << "], useJaccard = " << std::boolalpha << useJaccard
                  << ", expected = " << std::quoted(expected)
                  << ", actual = " << std::quoted(actual) << '\n';
    };

    auto testSimilarity = [&](const string& a,
                              const string& b,
                              double expected) {
        const auto actual = solution.similarity(a, b);
        const bool ok = std::abs(actual - expected) < 1e-12;
        ++total;
        passed += ok;

        std::cout << (ok ? "[PASS] " : "[FAIL] ")
                  << "similarity(" << std::quoted(a) << ", " << std::quoted(b)
                  << "), expected = " << expected
                  << ", actual = " << actual << '\n';
    };

    std::cout << "=== Part 1: Frequency ===\n";
    testPick({"aba", "ab", "abbcdd"}, false, "cdd");
    testPick({"ab", "cd", "aaa"}, false, "bcd");
    testPick({"ab", "cd"}, false, "abcd");
    testPick({"ab", "aabb", "aaa", "bbb"}, false, "");
    testPick({"ba", "ab", "ccc"}, false, "baab");
    testPick({"aaa", "bb"}, false, "aaabb");
    testPick({"abc"}, false, "abc");
    testPick({}, false, "");

    std::cout << "\n=== Part 2: Jaccard selection ===\n";
    testPick({"aab", "abb", "xyz"}, true, "xyz");
    testPick({"abc", "def", "xyz"}, true, "abcdefxyz");
    testPick({"ab", "ba"}, true, "abba");
    testPick({"abc", "abc", "xxy", "zz"}, true, "xxyzz");
    testPick({"ab", "ac", "bc"}, true, "abacbc");
    testPick({"abc"}, true, "abc");
    testPick({}, true, "");

    std::cout << "\n=== Part 3: Jaccard similarity ===\n";
    testSimilarity("baa", "abb", 0.5);
    testSimilarity("abc", "cba", 1.0);
    testSimilarity("abc", "xyz", 0.0);
    testSimilarity("aaa", "a", 1.0 / 3.0);
    testSimilarity("abb", "baa", 0.5);
    testSimilarity("", "abc", 0.0);
    testSimilarity("", "", 1.0);

    std::cout << "\n" << passed << "/" << total << " tests passed.\n";
    return passed == total ? 0 : 1;
}
