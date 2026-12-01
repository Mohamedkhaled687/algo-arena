# Task 7 — Poisoned Wine (Divide and Conquer)

## Problem Statement

One of **1,000 wine barrels** is poisoned[cite: 4]. Any amount of the poison causes death **exactly 30 days** after tasting[cite: 4]. A king has a feast in **five weeks (35 days)** and may use **10 testers**[cite: 4].

The task is to:

* Determine whether the king can identify the poisoned barrel in time with **10 testers**[cite: 4].
* Determine whether **8 testers** would also suffice within the 35-day deadline[cite: 4].
* Construct testing plans (`schedule`) and a `decoder` using **Divide and Conquer** (`designWineTests(testers: int) -> (possible: bool, schedule, decoder)`)[cite: 4].

---

## Key Mathematical Insight

Because the feast is in **35 days** and poison takes **30 days** to act, there is a **5-day window** (Day 0 and Day 5) to stagger tastings before Day 35:

* **Binary approach (1 tasting day — Day 0):** Each tester has **2 possible outcomes** (`survived` or `died` on Day 30), giving $2^T$ distinguishable states for $T$ testers[cite: 3, 4].
  * With **10 testers**: $2^{10} = 1024 \ge 1000$ $\rightarrow$ **Possible**[cite: 3, 4].
  * With **8 testers**: $2^8 = 256 < 1000$ $\rightarrow$ **Not possible** with a single day of tasting[cite: 3, 4].
* **Ternary / multi-day approach (Day 0 & Day 5):** Assigning barrels to `day0` (death on Day 30) or `day5` (death on Day 35) gives each tester **3 possible outcomes** (`survived`, `died day 30`, or `died day 35`), giving $3^T$ distinguishable states for $T$ testers[cite: 2].
  * With **8 testers**: $3^8 = 6561 \ge 1000$ $\rightarrow$ **Possible** within 35 days[cite: 2, 4].
  * With **7 testers**: $3^7 = 2187 \ge 1000$ $\rightarrow$ **Possible** in theory[cite: 2].
  * With **6 testers**: $3^6 = 729 < 1000$ $\rightarrow$ **Not possible**[cite: 2].

---

## Implementations

### 1. Binary Approach (10 Testers) — `poisoned_wine_binary.cpp`

* **Tasting schedule:** All tastings occur on **Day 0**[cite: 3].
* **Outcomes per tester:** `0` = survived, `1` = died [on Day 30](cite: 3).
* **Divide & Conquer:** `splitRange(lo, hi)` divides `[lo, hi)` into 2 halves (`ceil((hi - lo) / 2.0)`); tester `k` is assigned the upper half, and recursion narrows the candidate range `[lo, hi)` until 1 barrel remains[cite: 3].

### 2. Ternary Two-Wave Approach (8 Testers) — `poisoned_wine.cpp`

* **Tasting schedule:** Tastings are split across **Day 0** (results observed on Day 30) and **Day 5** (results observed on Day 35), finishing before the 35-day feast[cite: 2, 4].
* **Outcomes per tester:** `NONE` (`0`) = survived, `DAY30` (`1`) = died day 30 (tasted Day 0), `DAY35` (`2`) = died day 35 [tasted Day 5](cite: 2).
* **Divide & Conquer:** `splitRange(lo, hi)` splits `[lo, hi)` into 3 sub-ranges (`ceil((hi - lo) / 3.0)` each):
  * Part 0 (`[lo, b)`): not tasted by tester `k` (`NONE`)[cite: 2].
  * Part 1 (`[b, c)`): added to `day0` (`DAY30`)[cite: 2].
  * Part 2 (`[c, hi)`): added to `day5` (`DAY35`)[cite: 2].
* **Decoder:** `decodeBarrel` iterates through testers `k = 0, 1, ...` and selects `splitRange(lo, hi)[outcomes[k]]` to narrow `[lo, hi)` down to the poisoned barrel[cite: 2].

---

## Build and Run

Compile both C++ files with `g++` (C++17 or later):

```bash
g++ -std=c++17 -O2 poisoned_wine_binary.cpp -o binary_test
./binary_test

g++ -std=c++17 -O2 poisoned_wine.cpp -o ternary_test
./ternary_test
