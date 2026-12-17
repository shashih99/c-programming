# Zigzag Conversion

[LeetCode #6](https://leetcode.com/problems/zigzag-conversion/)

## Problem

Write the string `s` in a zigzag pattern on `numRows` rows, then read it row by
row. For `"PAYPALISHIRING"` with 3 rows:

```
P   A   H   N
A P L S I I G
Y   I   R
```

| Input                               | Output             |
|-------------------------------------|--------------------|
| `s = "PAYPALISHIRING", numRows = 3` | `"PAHNAPLSIIGYIR"` |
| `s = "PAYPALISHIRING", numRows = 4` | `"PINALSIGYAHRPI"` |
| `s = "A", numRows = 1`              | `"A"`              |

Constraints: `1 <= s.length <= 1000`; `s` has English letters, `','` and `'.'`;
`1 <= numRows <= 1000`.

## Approach: visit row by row

The pattern repeats every `cycle = 2 * (numRows - 1)` characters: `numRows`
going down, then `numRows - 2` going back up the diagonal.

For each cycle starting at index `j`:
- Every row `row` gets `s[j + row]`, from the vertical column.
- Each middle row (not the first or last) also gets `s[j + cycle - row]`, from
  the diagonal.

Loop over the rows, and within each row step `j` by `cycle`. The characters come
out in the final order, so they go straight into the result buffer without
building a grid.

Edge case: with `numRows == 1` the cycle would be 0, so return a copy of `s`.
The same holds when `numRows >= n`, since every character sits on its own row.

**Time:** O(n), since each character is copied once.
**Space:** O(1) beyond the returned string.

## Build & run

```sh
make run
```
