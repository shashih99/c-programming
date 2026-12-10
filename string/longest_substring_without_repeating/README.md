# Longest Substring Without Repeating Characters

[LeetCode #3](https://leetcode.com/problems/longest-substring-without-repeating-characters/)

## Problem

Given a string `s`, find the length of the longest substring without duplicate characters.

| Input        | Output | Substring |
|--------------|--------|-----------|
| `"abcabcbb"` | 3      | `"abc"`   |
| `"bbbbb"`    | 1      | `"b"`     |
| `"pwwkew"`   | 3      | `"wke"` (`"pwke"` is a subsequence, not a substring) |

Constraints: `0 <= s.length <= 5 * 10^4`; `s` has English letters, digits, symbols and spaces.

## Approach: sliding window with a last-seen table

Keep a window `[start, end]` that never contains a repeat, and an array
`lastSeen[256]` with the last index where each character appeared.

For each `end`:
1. If `lastSeen[c] >= start`, then `c` is already in the window. Move `start` to `lastSeen[c] + 1`.
2. Set `lastSeen[c] = end`.
3. Update `best = max(best, end - start + 1)`.

The `>= start` check matters. For `"abba"`, when the second `a` arrives, the
old `a` at index 0 is already outside the window (`start = 2`). Without the
check, `start` would jump back to 1.

**Time:** O(n), with one pass over the string.
**Space:** O(1), a fixed 256-entry table.

## Build & run

```sh
make run
```
