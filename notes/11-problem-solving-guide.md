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

---

## Queries

### Q1. Why consider a "degenerate parameter" as an edge case?

A **degenerate parameter** is a value of a problem's *parameter* (not the input
data) where the general solution stops working, usually because the pattern it
relies on collapses into something trivial. It's a different kind of edge case
from "the input is empty", so it gets its own row in the Step 3 checklist.

**Zigzag with `numRows == 1`.** The solution relies on:

```c
cycle = 2 * (numRows - 1);
for (j = 0; j + row < n; j += cycle)
```

With `numRows = 1`, `cycle = 0`, so `j += 0` never moves forward and the loop
**never ends**. The input string can be perfectly normal (`"PAYPALISHIRING"`)
and the code still hangs, purely because of the parameter value. One row means
there is no zigzag at all: the down-then-up shape the formula describes doesn't
exist. The fix is the early return: `if (numRows == 1) return copy of s`.

**`numRows >= n` is the milder version.** It doesn't break the formula: each
character lands on its own row, the extra rows stay empty, and the loop gives
the right answer. The early return there is a **shortcut**, not a bug fix.

**Why check for this on every problem.** Most algorithms use a parameter in
arithmetic, such as dividing by it, stepping by it or using it as a size.
These values commonly break that arithmetic:

| Problem | Degenerate value | What goes wrong |
|---|---|---|
| Zigzag | `numRows = 1` | step of 0, infinite loop |
| Rotate array by `k` | `k = 0`, `k >= n` | needs `k %= n`; `n = 0` divides by zero |
| Sliding window of size `k` | `k = 0` or `k > n` | empty window, or reading past the end |
| Split into `k` groups | `k = 1` or `k = n` | trivial answer; formulas may divide by `k - 1` |
| Matrix spiral | 1 row or 1 column | the "come back along the other side" step double-counts |

**Rule of thumb:** for every parameter, try **0, 1, and ≥ n** in your head and
ask whether any division or step size becomes 0, or whether an index goes past
`n`. That takes about 30 seconds and catches bugs that normal test inputs miss.

### Q2. How do I calculate time and space complexity, and check if it fits?

The "Max size" check in Step 3 has two parts: work out the **complexity** of
your algorithm, then plug in the **maximum `n`** from the constraints and
compare the result with what a computer can do in about 1 second.

#### Part 1: The budget, about 10⁸ operations per second

A rough rule: a typical judge or CPU runs about **10⁸ simple operations per
second** in C (comparisons, additions, array reads). Put the largest `n` into
your complexity and compare:

| Result | Verdict |
|---|---|
| ≤ 10⁷ | easily fits |
| about 10⁸ | borderline, depends on constants |
| ≥ 10⁹ | too slow, needs a better algorithm |

**Zigzag** has `n ≤ 1000`:
- O(n²) gives 1000² = **10⁶** operations, about 100× under budget, so it passes.
- Even O(n² log n) gives about 10⁷, which also passes.
- If `n` were 10⁵, then O(n²) gives 10¹⁰, which is too slow, and you would need
  O(n log n) or O(n).

The "n up to → target" table in Step 4 is this same calculation done in
reverse.

#### Part 2: Working out time complexity

Count **how many times the innermost line runs**, as a function of `n`. Then
keep only the fastest-growing term and drop constants.

| Code shape | Cost | Why |
|---|---|---|
| Single statement | O(1) | constant work |
| `for (i = 0; i < n; i++)` | O(n) | body runs n times |
| Two loops **one after another** | O(n) + O(n) = **O(n)** | sequential costs **add** |
| Loop **inside** a loop | O(n) × O(n) = **O(n²)** | nested costs **multiply** |
| `i *= 2` or `n /= 2` each step | **O(log n)** | halving reaches 1 after log₂n steps |
| Sort | O(n log n) | `qsort`, merge sort |
| Recursion | (number of calls) × (work per call) | draw the call tree |

Drop constants and smaller terms: `3n² + 5n + 7` becomes **O(n²)**, because at
n = 1000 the `n²` term is 99.8% of the total.

**Watch out for loops that hide work:**

```c
for (i = 0; i < strlen(s); i++)   // strlen is O(n) and runs every iteration, so O(n²)!
```

Calculate it once before the loop: `int n = strlen(s);`. Library calls like
`strlen`, `strcat`, `memmove` and `strstr` are loops themselves.

**Worked example, Zigzag:**

```c
for (row = 0; row < numRows; row++)          // outer: numRows times
    for (j = 0; j + row < n; j += cycle)     // inner: about n / cycle times
        out[k++] = s[j + row];               // ...plus maybe one more char
```

Multiplying naively gives `numRows × n/cycle`. Since `cycle ≈ 2·numRows`, that's
about `n / 2` iterations, each copying 1–2 characters. A better way to see it:
**every character is copied exactly once**, so it's **O(n)**.

**Lesson:** when nested loops make you think "O(n²)?", ask how many times each
element is actually touched in total. This also applies to sliding windows: two
nested loops, but `left` and `right` each move at most `n` times, so the total
is O(n).

**Recursion example:**

```c
int fib(int n) { return n < 2 ? n : fib(n-1) + fib(n-2); }
```

Each call makes 2 calls and the depth is n, so the call tree has about 2ⁿ nodes:
**O(2ⁿ)**. At n = 50 that's about 10¹⁵, far too slow. With memoization each
`fib(i)` is computed once: **O(n)**.

#### Part 3: Working out space complexity

Count the **extra memory** your algorithm uses as `n` grows. Input size isn't
counted. The output is usually not counted either, but say which convention
you're using.

| What you allocate | Space |
|---|---|
| A few `int` variables | O(1) |
| `malloc(n)`, `int arr[n]` | O(n) |
| `int grid[rows][n]` | O(rows × n) |
| `int seen[256]` (fixed alphabet) | **O(1)**, because it's constant whatever `n` is |
| Recursion depth `d` | **O(d)** stack, the hidden cost! |

**Zigzag:**
- Brute-force grid: `numRows × n` chars gives **O(numRows · n)**. At
  1000 × 1000 that's 1 MB, which fits, but it's wasteful.
- The cycle-formula solution: only `row`, `j`, `k` and `cycle` gives **O(1)**
  extra, plus the O(n) output buffer.

**Memory budget:** judges usually allow about 256 MB. An `int` is 4 bytes, so
roughly 6 × 10⁷ ints fit. A 10⁵ × 10⁵ int grid is 40 GB, which is too large.

#### Part 4: The routine to follow every time

1. **Read the constraints:** find the max `n` (and other sizes such as
   `numRows` or `k`).
2. **Pick the target:** look up `n` in the Step 4 table to see what complexity
   you need.
3. **Count your algorithm:** use the loop rules, and count total element
   visits, not just loop nesting.
4. **Plug in the numbers:** keep the result ≤ 10⁸ operations and ≤ about
   256 MB.
5. **Write it in the README:** `Time: O(n), since each character is copied
   once`. The "because" part is what builds the skill.
