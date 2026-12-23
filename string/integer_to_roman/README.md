# Integer to Roman (LeetCode 12)

[Problem link](https://leetcode.com/problems/integer-to-roman/)

Given an integer `num` in `[1, 3999]`, convert it to a Roman numeral.

## Examples

```
Input: num = 3749   Output: "MMMDCCXLIX"
Input: num = 58     Output: "LVIII"
Input: num = 1994   Output: "MCMXCIV"
```

## Approach: Greedy over a value table

Put the six subtractive forms in the table next to the seven basic symbols:

| Value | 1000 | 900 | 500 | 400 | 100 | 90 | 50 | 40 | 10 | 9 | 5 | 4 | 1 |
|-------|------|-----|-----|-----|-----|----|----|----|----|---|---|---|---|
| Symbol| M    | CM  | D   | CD  | C   | XC | L  | XL | X  | IX| V | IV| I |

Go through the table from the largest value down. While the value still fits
into `num`, append its symbol and subtract it. With the subtractive pairs in
the table, the greedy choice always gives the standard form, so no special
cases are needed.

- **Time:** O(1). The input is bounded, so the output is at most 15 chars.
- **Space:** O(1). A 16-byte buffer holds the longest output, `MMMDCCCLXXXVIII` (3888), plus `'\0'`.

The returned string is `malloc`'d, so the caller must `free` it (as LeetCode expects).

## Build & run

```bash
make run
```
