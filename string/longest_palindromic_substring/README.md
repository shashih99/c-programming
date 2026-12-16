# Longest Palindromic Substring

[LeetCode #5](https://leetcode.com/problems/longest-palindromic-substring/)

## Problem

Given a string `s`, return the longest palindromic substring in `s`.

| Input     | Output                         |
|-----------|--------------------------------|
| `"babad"` | `"bab"` (`"aba"` is also valid) |
| `"cbbd"`  | `"bb"`                         |

Constraints: `1 <= s.length <= 1000`; `s` has only digits and English letters.

## Approach: expand around center

A palindrome reads the same in both directions from its center. The center is
either one character (odd length, like `"aba"`) or the gap between two
characters (even length, like `"abba"`). A string of length `n` has `2n - 1`
centers.

For each index `i`:
1. Expand from `(i, i)` for odd lengths and from `(i, i + 1)` for even lengths,
   while `s[left] == s[right]`.
2. The loop stops one step past the palindrome on each side, so its length is
   `right - left - 1`.
3. If the length beats the best so far, record its start: `i - (len - 1) / 2`.
   The same formula works for odd and even lengths.

Finally, copy the best range into a new `malloc`'d string. The caller frees it.

**Time:** O(n²), since each of the `2n - 1` expansions can take O(n).
**Space:** O(1) beyond the returned string.

Manacher's algorithm solves this in O(n), but it is more complex, and
O(n²) is fast enough for `n <= 1000`.

## Build & run

```sh
make run
```
