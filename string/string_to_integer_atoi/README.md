# String to Integer (atoi)

[LeetCode #8](https://leetcode.com/problems/string-to-integer-atoi/)

## Problem

Convert a string to a signed 32-bit integer, following these steps in order:

1. **Whitespace:** skip leading spaces (`' '`).
2. **Sign:** read one optional `'-'` or `'+'`. With neither, the number is positive.
3. **Conversion:** read digits until a non-digit or the end of the string.
   Leading zeros are allowed. If no digits were read, the result is `0`.
4. **Rounding:** if the number is outside `[-2^31, 2^31 - 1]`, clamp it to the
   nearest end of that range.

| Input             | Output        |
|-------------------|---------------|
| `"42"`            | `42`          |
| `"   -042"`       | `-42`         |
| `"1337c0d3"`      | `1337`        |
| `"0-1"`           | `0`           |
| `"words and 987"` | `0`           |
| `"-91283472332"`  | `-2147483648` |

## Approach: one pass, four phases

Walk an index `i` through the string once:

- `while (s[i] == ' ') i++;`
- if `s[i]` is `+` or `-`, remember the sign and step past it (only one).
- while `s[i]` is a digit, `result = result * 10 + (s[i] - '0')`.
- return `sign * result`.

Anything after the digits is ignored, and any other character before them
(a letter, a second sign, a tab) stops the parse with no digits, giving `0`.

## Overflow without 64-bit

Build the magnitude as a positive `int` and check *before* each push:

```c
if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > 7))
    return sign == 1 ? INT_MAX : INT_MIN;
```

One check covers both signs. For a negative number, `214748364` followed by `8`
is exactly `INT_MIN`, which is also what clamping returns; anything larger
clamps to `INT_MIN` anyway. Because the check returns before `result` could
reach `2147483648`, `sign * result` never overflows.

Unlike [Reverse Integer](../../math/reverse_integer/) (which returns `0` on
overflow), atoi **clamps**.

## Complexity

- Time: O(n), one pass over the string.
- Space: O(1).

## Build and run

```bash
make run
```

Open [explainer.html](explainer.html) in a browser for an interactive
step-through.
