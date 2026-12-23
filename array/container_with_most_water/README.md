# Container With Most Water

[LeetCode #11](https://leetcode.com/problems/container-with-most-water/)

## Problem

Given `n` vertical lines, where line `i` has height `height[i]`, pick two
lines that, together with the x-axis, hold the most water. Return that amount.

The water between lines `i < j` is

```
(j - i) * min(height[i], height[j])
```

The container cannot be tilted, so the shorter line is the limit.

| Input                   | Output |
|-------------------------|--------|
| `[1,8,6,2,5,4,8,3,7]`   | `49`   |
| `[1,1]`                 | `1`    |
| `[4,3,2,1,4]`           | `16`   |

Constraints: `2 <= n <= 10^5`, `0 <= height[i] <= 10^4`.

## Approach: two pointers from the ends

Start with the widest pair, `left = 0` and `right = n - 1`. Then repeat
while `left < right`:

- compute the area of the pair and keep the best;
- move the pointer at the **shorter** line one step inward (on a tie, either).

## Why moving the shorter line is safe

Say `height[left] <= height[right]`. Every other pair that keeps `left` uses
some `right' < right`, so it is:

- **narrower**: `right' - left < right - left`, and
- **no taller**: its height is `min(height[left], height[right']) <= height[left]`.

So none of them can beat the area just measured, and `left` can be dropped for
good. Each step rules out one line and all its remaining pairs, so after
`n - 1` steps all `n(n-1)/2` pairs have been either measured or ruled out.

Moving the taller line gives no such guarantee: the width shrinks, but the
height is still capped by the shorter line, so the area can only go down.

## Overflow

The largest area is `(10^5 - 1) * 10^4 = 999,990,000`, below
`INT_MAX = 2,147,483,647`, so plain `int` is enough.

## Complexity

- Time: O(n), each step moves one pointer inward.
- Space: O(1).

The brute force checks every pair in O(n^2), which is too slow for `n = 10^5`.

## Build and run

```bash
make run
```

Open [explainer.html](explainer.html) in a browser for an interactive
step-through.
