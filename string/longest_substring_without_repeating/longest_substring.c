#include <stdio.h>
#include <string.h>

/**
 * Length of the longest substring without repeating characters.
 * Sliding window: lastSeen[c] stores the index of the last occurrence of c.
 * When c reappears inside the current window, move the window start past it.
 *
 * Time:  O(n)   - each character is visited once
 * Space: O(1)   - fixed 256-entry table (s may hold letters, digits, symbols, spaces)
 */
int lengthOfLongestSubstring(char* s) {
    int lastSeen[256];
    for (int i = 0; i < 256; i++) {
        lastSeen[i] = -1;
    }

    int best = 0;
    int start = 0;  // left edge of the current window

    for (int end = 0; s[end] != '\0'; end++) {
        unsigned char c = (unsigned char)s[end];

        // Repeat inside the window: jump start past the previous occurrence
        if (lastSeen[c] >= start) {
            start = lastSeen[c] + 1;
        }
        lastSeen[c] = end;

        int len = end - start + 1;
        if (len > best) {
            best = len;
        }
    }
    return best;
}

int main(void) {
    struct {
        char* input;
        int expected;
    } tests[] = {
        {"abcabcbb", 3},  // "abc"
        {"bbbbb", 1},     // "b"
        {"pwwkew", 3},    // "wke"
        {"", 0},
        {" ", 1},
        {"dvdf", 3},      // "vdf"
        {"abba", 2},      // start must not move backwards
        {"tmmzuxt", 5},   // "mzuxt"
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        int got = lengthOfLongestSubstring(tests[i].input);
        int ok = got == tests[i].expected;
        failed += !ok;
        printf("[%s] s = \"%s\" -> %d (expected %d)\n",
               ok ? "PASS" : "FAIL", tests[i].input, got, tests[i].expected);
    }
    printf("\n%d/%d passed\n", n - failed, n);
    return failed ? 1 : 0;
}
