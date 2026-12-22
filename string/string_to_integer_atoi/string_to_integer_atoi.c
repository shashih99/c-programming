#include <stdio.h>
#include <limits.h>

/**
 * LeetCode #8: String to Integer (atoi)
 *
 * Skip leading spaces, read an optional '+' or '-', then read digits until the
 * first non-digit. Clamp the result to [INT_MIN, INT_MAX]. The magnitude is
 * built as a positive int and checked *before* each step that could overflow.
 */
int myAtoi(char *s) {
    int i = 0;
    int sign = 1;
    int result = 0;

    // 1. Whitespace: skip leading ' ' (only the space character).
    while (s[i] == ' ')
        i++;

    // 2. Sign: at most one '+' or '-'.
    if (s[i] == '+' || s[i] == '-') {
        if (s[i] == '-')
            sign = -1;
        i++;
    }

    // 3. Conversion: read digits until the first non-digit.
    while (s[i] >= '0' && s[i] <= '9') {
        int digit = s[i] - '0';

        // 4. Rounding: result * 10 + digit must not pass INT_MAX = 2147483647.
        // For a negative number a last digit of 8 gives exactly INT_MIN,
        // which is also what clamping returns, so one check covers both signs.
        if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > 7))
            return sign == 1 ? INT_MAX : INT_MIN;

        result = result * 10 + digit;
        i++;
    }

    return sign * result;
}

int main(void) {
    struct { char *in; int want; } tests[] = {
        {"42", 42},
        {"   -042", -42},
        {"1337c0d3", 1337},
        {"0-1", 0},
        {"words and 987", 0},
        {"", 0},
        {"   ", 0},
        {"+1", 1},
        {"+-12", 0},
        {"-+12", 0},
        {"   +0 123", 0},
        {"00000-42a1234", 0},
        {"-000000000000001", -1},
        {"2147483647", INT_MAX},
        {"2147483648", INT_MAX},
        {"-2147483648", INT_MIN},
        {"-2147483649", INT_MIN},
        {"91283472332", INT_MAX},
        {"-91283472332", INT_MIN},
        {"21474836460", INT_MAX},
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        int got = myAtoi(tests[i].in);
        int ok = got == tests[i].want;
        failed += !ok;
        printf("%-4s myAtoi(\"%s\") = %d (expected %d)\n",
               ok ? "OK" : "FAIL", tests[i].in, got, tests[i].want);
    }

    printf("\n%d/%d passed\n", n - failed, n);
    return failed != 0;
}
