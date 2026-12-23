#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Convert an integer to a Roman numeral string (LeetCode 12)
 *
 * Greedy: walk the value table from largest to smallest, including the six
 * subtractive pairs (CM, CD, XC, XL, IX, IV). Append a symbol while it still
 * fits into the remaining number.
 *
 * Longest output in [1, 3999] is "MMMDCCCLXXXVIII" (3888) = 15 chars,
 * so a 16-byte buffer is enough.
 *
 * @param num: integer in range [1, 3999]
 * @return: malloc'd Roman numeral string (caller must free)
 */
char *intToRoman(int num) {
    static const int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    static const char *symbols[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

    char *result = malloc(16);
    if (result == NULL) {
        return NULL;
    }

    int pos = 0;
    for (int i = 0; i < 13 && num > 0; i++) {
        while (num >= values[i]) {
            num -= values[i];
            for (const char *p = symbols[i]; *p; p++) {
                result[pos++] = *p;
            }
        }
    }
    result[pos] = '\0';

    return result;
}

static void test(int num, const char *expected) {
    char *r = intToRoman(num);
    printf("num = %4d -> %-16s expected %-16s %s\n", num, r, expected,
           (r && strcmp(r, expected) == 0) ? "PASS" : "FAIL");
    free(r);
}

int main(void) {
    test(3749, "MMMDCCXLIX");   // Example 1
    test(58, "LVIII");          // Example 2
    test(1994, "MCMXCIV");      // Example 3
    test(1, "I");
    test(4, "IV");
    test(9, "IX");
    test(40, "XL");
    test(90, "XC");
    test(400, "CD");
    test(900, "CM");
    test(3888, "MMMDCCCLXXXVIII"); // longest output
    test(3999, "MMMCMXCIX");       // max
    return 0;
}
