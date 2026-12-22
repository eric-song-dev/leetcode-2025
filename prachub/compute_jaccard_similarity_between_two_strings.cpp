/*
Compute Jaccard Similarity Between Two Strings
medium
Moveworks
Software Engineer
Quick Overview
This question evaluates string tokenization, set-based similarity metrics (Jaccard index) and basic set operations, testing competency in text processing and algorithmic reasoning within the Coding & Algorithms domain and requiring practical application of these concepts.

Given two strings a and b, compute their Jaccard similarity based on token sets.

Tokenization rules
Convert to lowercase.
Split on any non-alphabetic character (spaces, punctuation, digits, etc.).
Discard empty tokens.
Treat each string as a set of unique tokens (duplicates are ignored).
Jaccard similarity
Let A be the token set from a and B the token set from b.

J(A, B) = |A ∩ B| / |A ∪ B|
Return the similarity as a floating-point number.

Edge case
If both token sets are empty, define the similarity as 1.0.
Example
a = "I like coffee, coffee"
b = "coffee is great"
A = {i, like, coffee}, B = {coffee, is, great}
Intersection size = 1, Union size = 5 → similarity = 0.2
Examples
Example 1
Input
("I like coffee, coffee", "coffee is great")
Output
0.2
Notes
A = {i, like, coffee}, B = {coffee, is, great}. Intersection {coffee} = 1, union size = 5 → 1/5 = 0.2.
Example 2
Input
("", "")
Output
1.0
Notes
Both token sets are empty, so by definition the similarity is 1.0.
Constraints
0 <= len(a), len(b)
Strings may contain letters, digits, punctuation, and whitespace.
Tokenization is case-insensitive; split on any non-alphabetic character.
If both token sets are empty, the result is defined as 1.0.
*/

#include <string>
#include <set>
#include <unordered_set>
#include <cctype>
using namespace std;
class Solution {
private:
    std::unordered_set<std::string> tokenize(const std::string& s) {
        std::unordered_set<std::string> tokens;
        std::string word;

        for (const auto ch : s) {
            if (std::isalpha(ch)) {
                word += std::tolower(ch);
            } else if (!word.empty()) {
                tokens.insert(word);
                word.clear();
            }
        }

        if (!word.empty()) {
            tokens.insert(word);
            word.clear();
        }

        return tokens;
    }

    double similarity(const std::string& a, const std::string& b) {
        std::vector<int> freqA(26, 0);
        std::vector<int> freqB(26, 0);

        for (const auto ch : a) {
            ++freqA[ch - 'a'];
        }

        for (const auto ch : a) {
            ++freqB[ch - 'a'];
        }

        int intersectionSize = 0;
        int unionSize = 0;

        for (int i = 0; i < 26; ++i) {
            intersectionSize += std::min(freqA[i], freqB[i]);
            unionSize += std::max(freqA[i], freqB[i]);
        }

        return (double)intersectionSize / unionSize;
    }

    std::string pickCharacters(const std::vector<std::string>& words) {
        const int n = words.size();

        std::vector<double> scores(n, 0);
        double minScore = 1.0;

        for (int i = 0; i < n; ++i) {
            std::vector<int> freq(26, 0);
            int maxFreq = 0;

            for (const auto ch : words[i]) {
                ++freq[ch - 'a'];
                maxFreq = std::max(maxFreq, freq[ch - 'a']);
            }

            scores[i] = (double)maxFreq / words[i].size();
            minScore = std::min(minScore, scores[i]);
        }

        std::vector<bool> excluded(26, false);

        for (int i = 0; i < n; ++i) {
            if (scores[i] == minScore) {
                continue;
            }

            for (char ch : words[i]) {
                excluded[ch - 'a'] = true;
            }
        }

        std::string res;

        for (int i = 0; i < n; ++i) {
            if (scores[i] != minScore) {
                continue;
            }

            for (const auto ch : words[i]) {
                if (!excluded[ch - 'a']) {
                    res += ch;
                }
            }
        }

        return res;
    }

public:
    double jaccardSimilarity(string a, string b) {
        auto setA = tokenize(a);
        auto setB = tokenize(b);

        // edge case
        if (setA.empty() && setB.empty()) {
            return 1.0;
        }

        int intersectionSize = 0;

        for (const auto& token : setA) {
            if (setB.count(token)) {
                ++intersectionSize;
            }
        }

        int unionSize = setA.size() + setB.size() - intersectionSize;
        
        return (double)intersectionSize / unionSize;
    }
};