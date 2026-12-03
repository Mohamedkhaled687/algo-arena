# Task 7 — Poisoned Wine (Divide and Conquer)

## Problem Statement

One of **1,000 wine barrels** is poisoned. Any amount of the poison causes death **exactly 30 days** after tasting. A king has a feast in **five weeks (35 days)** and may use **10 testers**.

The task is to:

* Determine whether the king can identify the poisoned barrel in time with **10 testers**.
* Determine whether **8 testers** would also suffice within the 35-day deadline.
* Construct a testing plan (`schedule`) and a `decoder` using **Divide and Conquer**:
  `designWineTests(testers: int) -> (possible: bool, schedule, decoder)`

---

## Key Idea

The poison takes 30 days to act and the feast is on Day 35, so testers can taste on **Day 0** (death on Day 30) or on **Day 1** (death on Day 31). Both outcomes are observable before the feast, with a few days to spare.

This gives every tester **3 possible outcomes**:

| Outcome | Meaning |
|:--------|:--------|
| `NONE` (0) | Survived — the poisoned barrel was not among the barrels this tester drank |
| `DAY30` (1) | Died on Day 30 — the poisoned barrel was tasted on Day 0 |
| `DAY31` (2) | Died on Day 31 — the poisoned barrel was tasted on Day 1 |

With $T$ testers there are $3^T$ distinguishable outcomes, so the plan works whenever $3^T \ge 1000$.

| Testers | States | Enough for 1,000 barrels? |
|:-------:|:------:|:-------------------------:|
| 10 | $3^{10} = 59049$ | Yes |
| 8 | $3^{8} = 6561$ | Yes — **possible** within 35 days |
| 7 | $3^{7} = 2187$ | Yes |
| 6 | $3^{6} = 729$ | No — **not possible** |

So the answers are: **10 testers suffice**, and **8 testers also suffice**.

---

## How the Algorithm Works

The barrels are numbered `0 … 999` and handled as a half-open range `[lo, hi)`.

### Divide — `splitRange(lo, hi)`

Splits `[lo, hi)` into 3 sub-ranges, each of size `ceil((hi - lo) / 3.0)` (the last one may be smaller):

* Part 0 — `[lo, b)`: not tasted by tester `k` (`NONE`)
* Part 1 — `[b, c)`: added to tester `k`'s `day0` list (`DAY30`)
* Part 2 — `[c, hi)`: added to tester `k`'s `day1` list (`DAY31`)

### Conquer — `assignTesters(d, lo, hi, k)`

1. **Base case:** if only one barrel is left (`hi - lo <= 1`), stop.
2. Split the range into 3 parts and give tester `k` the barrels of Part 1 (Day 0) and Part 2 (Day 1).
3. Recurse on each of the 3 parts using tester `k + 1`.

All ranges at the same recursion depth share the same tester, so each tester separates the three parts at its level.

### Decoder — `decodeBarrel(d, outcomes)`

Starting from `[0, barrels)`, for `k = 0, 1, ...` the decoder takes `splitRange(lo, hi)[outcomes[k]]` as the new range. It stops when one barrel remains; that barrel is the poisoned one.

### Note on tester usage

Each split divides the range by 3 (rounding up), so 1000 barrels shrink as 1000 → 334 → 112 → 38 → 13 → 5 → 2 → 1. This takes **7 levels**, so a design with 8 testers only needs the first 7; the 8th tester's schedule stays empty.

---

## Program Output

`main()` does the following:

* Builds the design for **8 testers** and checks that it is possible.
* Simulates the poisoned barrel being `0`, `400`, `777`, and `999`, printing each tester's outcome and whether the decoder is `CORRECT`.
* For **10, 8, 7, and 6** testers, prints whether the design is possible and, if so, whether the decoder identifies **all 1000** barrels correctly.

---

## Build and Run

Compile with `g++` (C++17 or later):

```bash
g++ -std=c++17 -O2 poisoned_wine.cpp -o ternary_test
./ternary_test
```
