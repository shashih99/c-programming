#include <stdio.h>

/**
 * LeetCode #11: Container With Most Water
 *
 * Start with one pointer at each end. The water a pair holds is
 * width * min(height[left], height[right]), so the shorter line is the limit.
 * Every pair that keeps the shorter line and moves the other end inward is
 * narrower and no taller, so it can be skipped: move the shorter line instead.
 */
int maxArea(int *height, int heightSize) {
    int left = 0;
    int right = heightSize - 1;
    int best = 0;

    while (left < right) {
        int width = right - left;
        int h = height[left] < height[right] ? height[left] : height[right];
        int area = width * h; // at most 99999 * 10000, fits in an int

        if (area > best)
            best = area;

        // Drop the shorter line: no pair that keeps it can beat this area.
        if (height[left] < height[right])
            left++;
        else
            right--;
    }

    return best;
}

int main(void) {
    struct { int h[12]; int n; int want; } tests[] = {
        {{1, 8, 6, 2, 5, 4, 8, 3, 7}, 9, 49},
        {{1, 1}, 2, 1},
        {{4, 3, 2, 1, 4}, 5, 16},
        {{1, 2, 1}, 3, 2},
        {{1, 2, 4, 3}, 4, 4},
        {{2, 3, 4, 5, 18, 17, 6}, 7, 17},
        {{0, 0}, 2, 0},
        {{0, 5}, 2, 0},
        {{1, 0, 0, 0, 0, 0, 0, 2, 2}, 9, 8},
        {{5, 5, 5, 5, 5}, 5, 20},
        {{1, 2, 3, 4, 5, 6}, 6, 9},
        {{6, 5, 4, 3, 2, 1}, 6, 9},
    };
    int n = sizeof(tests) / sizeof(tests[0]);
    int failed = 0;

    for (int i = 0; i < n; i++) {
        int got = maxArea(tests[i].h, tests[i].n);
        int ok = got == tests[i].want;
        failed += !ok;
        printf("%-4s maxArea([", ok ? "OK" : "FAIL");
        for (int j = 0; j < tests[i].n; j++)
            printf(j ? ",%d" : "%d", tests[i].h[j]);
        printf("]) = %d (expected %d)\n", got, tests[i].want);
    }

    // Largest input allowed: 10^5 lines of height 10^4. 99999 * 10000 fits.
    static int big[100000];
    for (int j = 0; j < 100000; j++)
        big[j] = 10000;
    int got = maxArea(big, 100000);
    int ok = got == 999990000;
    failed += !ok;
    n++;
    printf("%-4s maxArea(100000 x 10000) = %d (expected 999990000)\n",
           ok ? "OK" : "FAIL", got);

    printf("\n%d/%d passed\n", n - failed, n);
    return failed != 0;
}
