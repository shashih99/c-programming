# Problem-Solving Guide

How to approach a coding problem, build a coding technique and style, and
remember algorithms. The running example is
[Zigzag Conversion](../string/zigzag_conversion/README.md).

---

## 1. How to approach a coding problem

Follow the same fixed steps every time. Most bugs come from skipping steps 1–3
and starting to code too early.

### Step 1: Restate the problem in your own words
Write it as **input → output** in one sentence.

> Zigzag: "Given a string and a row count, write the characters down and
> diagonally up across the rows, then return the rows joined together."

If you can't say it in one sentence, you don't understand it yet. Re-read the
problem.

### Step 2: Work examples by hand, on paper
- Do the given example yourself without looking at the answer.
- Then make up **your own** small example (Zigzag: `"ABCDEFG"`, 3 rows).
- Write **indices**, not just letters. Patterns show up in the indices:

```
row 0: 0       4       8        → step 4
row 1: 1   3   5   7   9        → alternates 2, 2 … (cycle - 2*row, then 2*row)
row 2: 2       6       10       → step 4
```

This one table is the whole solution: `cycle = 2*(numRows-1)`.

### Step 3: List edge cases before writing code

| Category | Ask yourself | Zigzag |
|---|---|---|
| Empty / minimum | n = 0, n = 1? | `"A"` |
| Degenerate parameter | k = 0, k = 1, k ≥ n? | `numRows == 1` makes cycle 0, an infinite loop |
| All same / sorted / reversed | does order matter? | — |
| Max size | does O(n²) fit? | n ≤ 1000, so even O(n²) would pass |
| C-specific | null terminator, overflow, malloc size | allocate `n + 1` |

### Step 4: Start with brute force, then improve
1. **Brute force first:** build a 2D grid, fill it by walking down and up, then
   read it row by row. O(n·rows) memory.
2. **Ask "what am I wasting?"** Most grid cells are empty, so drop the grid.
3. **Better (simulation):** keep `numRows` strings and append each character to
   its current row, flipping direction at the top and bottom.
4. **Best (math):** compute each character's position directly from the cycle
   formula.

Use the constraints to guess the target complexity:

| n up to | Target |
|---|---|
| 10–20 | O(2ⁿ), backtracking |
| 100–500 | O(n³) |
| 10³–10⁴ | O(n²) |
| 10⁵–10⁶ | O(n log n) or O(n) |
| 10⁹+ | O(log n) or O(1), math or binary search |

### Step 5: Write pseudocode before C

```
if rows == 1 or rows >= n: return copy(s)
cycle = 2*(rows-1)
for row in 0..rows-1:
    for j = 0; j + row < n; j += cycle:
        out += s[j+row]
        if row not first/last and j+cycle-row < n:
            out += s[j+cycle-row]
```

Translating pseudocode into C is easy. Designing and fighting C syntax at the
same time is where mistakes happen.

### Step 6: Code it, then dry-run it
Trace your own small example through the **code** (not your idea of the code)
and write down the variable values in a table. This catches off-by-one errors
before the compiler does.

### Step 7: Test the edge cases from Step 3
Put them in `main()` as asserts so every `make run` re-checks them.

### Step 8: Write it down
Add a README with the approach, complexity and edge cases. Writing it is also
what helps you remember it (see section 3).

**If you're stuck for more than 20–30 minutes:** read only the *hint* or the
*name of the technique* (for example "two pointers"), then try again. If still
stuck, read the solution, close it, and write it again from memory the next
day.

---

## 2. How to develop a coding technique and style

### A. Pick a small set of patterns and get very good at them

| Pattern | Recognize it when… | Example in this repo |
|---|---|---|
| Two pointers | sorted array, palindrome, pair sum | `string/valid_palindrome` |
| Sliding window | "longest/shortest substring/subarray with…" | `string/longest_substring_without_repeating` |
| Hash map / counting | "seen before?", frequency, anagram | — |
| Prefix sum | range sums, subarray sum = k | — |
| Binary search | sorted input, or "minimum X such that…" | `binary_search/` |
| Stack / monotonic stack | matching brackets, "next greater element" | `stack/` |
| Linked list fast/slow | cycle, middle, kth from end | `linked_list/` |
| Tree DFS / BFS | anything with a tree | `tree/` |
| Expand around center | palindromic substrings | `string/longest_palindromic_substring` |
| Simulation / index math | "write in pattern X" | `string/zigzag_conversion` |
| Bit manipulation | "single number", powers of 2, XOR tricks | `bit_manipulation/` |
| DP | "number of ways", "min/max cost", overlapping choices | `dynamic_programming/` |
| Greedy | local best choice works (intervals, jumps) | — |
| Backtracking | "all combinations/permutations/subsets" | — |
| Graph BFS/DFS, topological sort | grids, dependencies | — |

Practice **by pattern, not at random**: do 5–8 problems of one pattern in a row
until the template comes automatically, then move to the next.

### B. Keep a personal template for each pattern
Sliding-window skeleton in C:

```c
int left = 0, best = 0;
for (int right = 0; right < n; right++) {
    /* add s[right] to window state */
    while (/* window invalid */) {
        /* remove s[left] from window state */
        left++;
    }
    best = max(best, right - left + 1);
}
```

Once you've memorized the shape, you only have to fill in the conditions.

### C. Style rules for C that prevent bugs
1. **Name things for what they mean:** `cycle`, `row`, `left`, `right`, not
   `a`, `b`, `t`.
2. **Handle edge cases first with an early return**, so the main logic stays
   clean.
3. **Keep one loop invariant in mind and write it as a comment**, for example
   `/* window s[left..right] has no repeats */`.
4. **Use half-open ranges `[lo, hi)`** consistently. Mixing styles causes
   off-by-one errors.
5. **Keep functions small:** a helper like `expand(s, l, r)` beats nested loops
   4 levels deep.
6. **Memory discipline:** every `malloc` gets a size of `n + 1` for strings, a
   NULL check, and a matching `free` in the test code.
7. **Compile strictly:** `-Wall -Wextra -Werror -fsanitize=address,undefined -g`.
   The sanitizers catch out-of-bounds reads that would otherwise silently
   "work".
8. **Use `const char *` for inputs** you don't modify.

### D. Improve through review
- After solving, read 2–3 top solutions and note **one** idea you didn't have.
- Re-solve old problems after 2 weeks. If your new code is shorter and clearer,
  your style is improving.
- Time yourself on Easy problems (target 15 min) and Mediums (target 30–40 min).

---

## 3. How to remember algorithms

### A. Remember the key insight, not the code
Every algorithm comes down to **one sentence plus one picture**. Store that,
and rebuild the code from it.

| Algorithm | One-sentence insight |
|---|---|
| Zigzag | "Pattern repeats every `2(rows−1)`; middle rows get a second char at `cycle − row`." |
| Sliding window | "Grow right always; shrink left only while the window is invalid." |
| Binary search | "Keep the answer inside `[lo, hi)`; each step throws away half." |
| Expand around center | "Every palindrome has a center: 2n−1 centers, expand each." |
| Kadane | "Either extend the previous subarray or start fresh here." |
| Floyd cycle | "Fast moves 2, slow moves 1. If there's a cycle they meet." |
| DP | "Define `dp[i]` in words first; the recurrence follows from the last choice." |

### B. Spaced repetition (the most effective method)
Review each solved problem on this schedule:
**day 1 → day 3 → day 7 → day 21 → day 60**.

- At each review, **don't re-read the solution**. Look only at the problem
  title and try to say the insight and complexity out loud, or write the code
  on paper.
- If you fail, reset that problem to day 1.

### C. Active recall instead of re-reading
Re-reading makes you feel like you know it. Recall actually tests it.

- Close the README and write the approach from memory.
- Explain it to an imaginary beginner (like the zigzag `explainer.html`).
- Write the code on paper or in a blank file without autocomplete.

### D. Connect new problems to ones you know
When you learn something new, ask "which problem I already know is this like?"

- *Longest substring without repeating* → sliding window + "seen" array
- *Minimum window substring* → same template, different "invalid" condition
- *Zigzag* → same "cycle/stride math" idea as matrix traversals and circular
  buffers

### E. Keep a one-page cheat sheet per pattern
For each pattern, put on one page: the recognition triggers, the template code,
3 example problems, and common bugs. Re-read it before practice sessions and
interviews.

### F. Derive instead of memorize
If you understand *why* something works, you can rebuild it under pressure. For
Zigzag you don't need to memorize `j + cycle - row`: draw 4 rows, number the
positions, and you'll see it in 30 seconds. Practice drawing small examples
until it becomes a habit.

---

## Weekly routine

| Day | Activity |
|---|---|
| Mon–Fri | 1–2 new problems from **this week's pattern**, following the 8 steps |
| Daily (10 min) | Spaced-repetition reviews that are due |
| Saturday | Re-solve 3 old problems from scratch, timed |
| Sunday | Update that pattern's cheat sheet; choose next week's pattern |
