#include <stdio.h>
#include <limits.h>

/**
 * LeetCode #7: Reverse Integer
 *
 * Reverse the digits of a signed 32-bit integer x. If the result falls outside
 * [INT_MIN, INT_MAX], return 0. No 64-bit types are allowed, so overflow is
 * checked *before* the step that would cause it.
 */
int reverse(int x) {
    int rev = 0;

    while (x != 0) {
        int digit = x % 10;  // C truncates toward zero: -123 % 10 == -3
        x /= 10;

        // rev * 10 + digit must stay within range.
        // INT_MAX = 2147483647 -> last digit 7
        // INT_MIN = -2147483648 -> last digit -8
        if (rev > INT_MAX / 10 || (rev == INT_MAX / 10 && digit > 7))
            return 0;
        if (rev < INT_MIN / 10 || (rev == INT_MIN / 10 && digit < -8))
            return 0;

        rev = rev * 10 + digit;
    }

    return rev;
}

int main(void) {
    struct { int in; int want; } tests[] = {
        {123, 321},
        {-123, -321},
        {120, 21},
        {0, 0},
        {1534236469, 0},     // 9646324351 overflows
        {INT_MAX, 0},        // 7463847412 overflows
        {INT_MIN, 0},        // -8463847412 overflows
        {1463847412, 2147483641},
        {-2147483412, -2143847412},
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        int got = reverse(tests[i].in);
        int ok = got == tests[i].want;
        failed += !ok;
        printf("%-4s reverse(%d) = %d (expected %d)\n",
               ok ? "OK" : "FAIL", tests[i].in, got, tests[i].want);
    }

    printf("\n%d/%d passed\n", n - failed, n);
    return failed != 0;
}
