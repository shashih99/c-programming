#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Zigzag conversion.
 * Characters go down rows 0..numRows-1, then diagonally back up, repeating
 * with period cycle = 2 * (numRows - 1). Instead of simulating the grid, read
 * the output row by row straight from s:
 *   - row 0 and the last row hit one character per cycle: j + row
 *   - a middle row hits two per cycle: j + row (going down)
 *     and j + cycle - row (coming back up)
 *
 * Time:  O(n) - every character is copied exactly once
 * Space: O(1) - aside from the returned string
 */

// Returns a malloc'd string; the caller frees it (LeetCode convention).
char* convert(char* s, int numRows) {
    int n = (int)strlen(s);
    char* result = malloc(n + 1);
    if (result == NULL) {
        return NULL;
    }

    // One row (or more rows than characters) leaves the string unchanged.
    if (numRows == 1 || numRows >= n) {
        memcpy(result, s, n + 1);
        return result;
    }

    int cycle = 2 * (numRows - 1);
    int k = 0;

    for (int row = 0; row < numRows; row++) {
        for (int j = 0; j + row < n; j += cycle) {
            result[k++] = s[j + row];  // vertical column

            // Middle rows also get one character from the diagonal.
            int diag = j + cycle - row;
            if (row != 0 && row != numRows - 1 && diag < n) {
                result[k++] = s[diag];
            }
        }
    }

    result[k] = '\0';
    return result;
}

int main(void) {
    struct {
        char* input;
        int numRows;
        char* expected;
    } tests[] = {
        {"PAYPALISHIRING", 3, "PAHNAPLSIIGYIR"},
        {"PAYPALISHIRING", 4, "PINALSIGYAHRPI"},
        {"A", 1, "A"},
        {"AB", 1, "AB"},
        {"AB", 2, "AB"},
        {"ABC", 5, "ABC"},             // more rows than characters
        {"ABCDE", 2, "ACEBD"},
        {"ABCDEFG", 3, "AEBDFCG"},
        {"Hello,World.", 4, "HWe,o.lordll"}, // ',' and '.' are allowed too
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        char* got = convert(tests[i].input, tests[i].numRows);
        int ok = got != NULL && strcmp(got, tests[i].expected) == 0;
        failed += !ok;
        printf("[%s] s = \"%s\", numRows = %d -> \"%s\" (expected \"%s\")\n",
               ok ? "PASS" : "FAIL", tests[i].input, tests[i].numRows,
               got ? got : "(null)", tests[i].expected);
        free(got);
    }
    printf("\n%d/%d passed\n", n - failed, n);
    return failed ? 1 : 0;
}
