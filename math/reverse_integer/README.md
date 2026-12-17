# Reverse Integer

[LeetCode #7](https://leetcode.com/problems/reverse-integer/)

## Problem

Given a signed 32-bit integer `x`, return `x` with its digits reversed. If the
reversed value falls outside `[-2^31, 2^31 - 1]`, return `0`. Assume the
environment cannot store 64-bit integers.

| Input            | Output |
|------------------|--------|
| `x = 123`        | `321`  |
| `x = -123`       | `-321` |
| `x = 120`        | `21`   |
| `x = 1534236469` | `0`    |

## Approach: pop and push digits

Repeatedly take the last digit off `x` (`x % 10`, `x /= 10`) and append it to
`rev` (`rev = rev * 10 + digit`).

In C, `%` and `/` truncate toward zero, so `-123 % 10 == -3`. Negative numbers
need no special case: every digit comes out negative and `rev` builds up
negative.

## Overflow without 64-bit

`rev * 10 + digit` can overflow, so check *before* computing it:

- Positive: overflow if `rev > INT_MAX / 10`, or `rev == INT_MAX / 10` and
  `digit > 7` (`INT_MAX = 2147483647`).
- Negative: overflow if `rev < INT_MIN / 10`, or `rev == INT_MIN / 10` and
  `digit < -8` (`INT_MIN = -2147483648`).

The digit checks never actually fire for a 32-bit input: when `rev` reaches
`214748364` it has 9 digits, so `x` has a single digit left, and that digit is
the input's leading digit, which is at most 2. The checks are kept anyway so the
bound is explicit.

## Complexity

- Time: O(log₁₀ |x|), one step per digit (at most 10).
- Space: O(1).

## Build and run

```bash
make run
```
