#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Longest palindromic substring.
 * Expand around center: every palindrome mirrors around its center, which is
 * either one character (odd length) or the gap between two (even length).
 * There are 2n - 1 centers; expand each outwards while the ends match.
 *
 * Time:  O(n^2) - each of the 2n-1 expansions can run O(n)
 * Space: O(1)   - aside from the returned string
 */

// Expand from s[left..right] while it stays a palindrome; return its length.
static int expand(const char* s, int n, int left, int right) {
    while (left >= 0 && right < n && s[left] == s[right]) {
        left--;
        right++;
    }
    // Loop overshoots by one on each side: palindrome is s[left+1 .. right-1]
    return right - left - 1;
}

// Returns a malloc'd string; the caller frees it (LeetCode convention).
char* longestPalindrome(char* s) {
    int n = (int)strlen(s);
    int bestStart = 0;
    int bestLen = n > 0 ? 1 : 0;

    for (int i = 0; i < n; i++) {
        int odd = expand(s, n, i, i);       // center on s[i]
        int even = expand(s, n, i, i + 1);  // center between s[i] and s[i+1]
        int len = odd > even ? odd : even;

        if (len > bestLen) {
            bestLen = len;
            bestStart = i - (len - 1) / 2;  // works for both odd and even
        }
    }

    char* result = malloc(bestLen + 1);
    if (result == NULL) {
        return NULL;
    }
    memcpy(result, s + bestStart, bestLen);
    result[bestLen] = '\0';
    return result;
}

static int isPalindrome(const char* s) {
    int i = 0, j = (int)strlen(s) - 1;
    while (i < j) {
        if (s[i++] != s[j--]) return 0;
    }
    return 1;
}

int main(void) {
    // Several answers can be valid ("babad" -> "bab" or "aba"), so a result
    // passes if it is a palindrome, a substring of s, and has the expected length.
    struct {
        char* input;
        int expectedLen;
    } tests[] = {
        {"babad", 3},           // "bab" or "aba"
        {"cbbd", 2},            // "bb"
        {"a", 1},
        {"ac", 1},
        {"bb", 2},
        {"racecar", 7},
        {"forgeeksskeegfor", 10},  // "geeksskeeg"
        {"abacdfgdcaba", 3},    // "aba" (reversed-string LCS trap)
        {"aaaa", 4},
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        char* got = longestPalindrome(tests[i].input);
        int ok = got != NULL && (int)strlen(got) == tests[i].expectedLen &&
                 isPalindrome(got) && strstr(tests[i].input, got) != NULL;
        failed += !ok;
        printf("[%s] s = \"%s\" -> \"%s\" (expected length %d)\n",
               ok ? "PASS" : "FAIL", tests[i].input, got ? got : "(null)",
               tests[i].expectedLen);
        free(got);
    }
    printf("\n%d/%d passed\n", n - failed, n);
    return failed ? 1 : 0;
}
