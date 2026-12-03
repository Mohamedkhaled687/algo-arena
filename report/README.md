# LaTeX Report Workflow (EED461 — 2026/2027)

## File Ownership (Zero Merge-Conflict Setup)

Edit **only** your assigned section file and your screenshot files in `report/figures/`. Do not touch teammates' files.

| Member | Section File                           | Screenshot Files (`report/figures/`)                                                          |
| :----- | :------------------------------------- | :-------------------------------------------------------------------------------------------- |
| Task 1 | `sections/task1_coin_removal.tex`      | `task1_test1.png`, `task1_test2.png`, `task1_test3.png`                                       |
| Task 2 | `sections/task2_domino_tiling.tex`     | `task2_test1.png`, `task2_test2.png`, `task2_test3.png`                                       |
| Task 3 | `sections/task3_security_switches.tex` | `task3_test1.png`, `task3_test2.png`, `task3_test3.png`                                       |
| Task 4 | `sections/task4_point_coloring.tex`    | `task4_test1_edge.png`, `task4_test2_normal.png`, `task4_test3_trap.png`, `task4_run_all.png` |
| Task 5 | `sections/task5_round_table.tex`       | `task5_test1.png`, `task5_test2.png`, `task5_test3.png`                                       |
| Task 6 | `sections/task6_killing_squares.tex`   | `task6_test1.png`, `task6_test2.png`, `task6_test3.png`                                       |
| Task 7 | `sections/task7_poisoned_wine.tex`     | `task7_test1.png`, `task7_test2.png`, `task7_test3.png`                                       |
| Task 8 | `sections/task8_colored_tromino.tex`   | `task8_test1.png`, `task8_test2.png`, `task8_test3.png`                                       |

Only one designated integrator should edit `report/main.tex` (for the Cover Page table and final GitHub/Presentation URLs).

## Mandatory Formatting Rules

1. **Do NOT edit `main.tex` preamble** or paste `\documentclass`, `\begin{document}`, or `\usepackage` inside `sections/*.tex`.
2. **Do NOT paste raw C++/Python/Java source code** in the report (source code lives in the GitHub repo; use prose, math, or concise `algorithm`/`algpseudocode` pseudocode).
3. **Do NOT use `\begin{figure}[htbp]`** — always use the provided `\screenshotbox{figures/...}{Caption}` macro (which enforces `[H]` so screenshots never float into another teammate's task).
4. **Do NOT fake terminal screenshots** with text boxes; drop real PNG captures into `report/figures/`.
5. **Escape LaTeX special characters** (`\_`, `\%`, `\&`, `\#`) inside prose and captions.

## Compiling Locally or on Overleaf

- **Local (`pdflatex`):** Run twice from inside `report/` to resolve cross-references and page numbers:
  ```bash
  cd report
  pdflatex -interaction=nonstopmode main.tex
  pdflatex -interaction=nonstopmode main.tex
  ```
- **OverLeaf:** Upload the `report/` folder contents and set `main.tex` as the Main Document in Menu.

---

### Remaining `[TODO]` Checklist Before Final PDF Submission

1. **Your Task 4 PNGs:** Save/rename your 4 attached terminal screenshots into `report/figures/` as:
   - `report/figures/task4_test1_edge.png`
   - `report/figures/task4_test2_normal.png`
   - `report/figures/task4_test3_trap.png`
   - `report/figures/task4_run_all.png`
2. **Cover Page (`report/main.tex`):** Fill in your student name, ID.
3. **Teammate Sections (`task1`–`task3`, `task5`–`task8`):** All 7 blueprint files intentionally contain `[TODO]` placeholders and zero fabricated solutions; teammates must populate their own Assumptions, Algorithm Explanation, $\ge 3$ Test Cases + real PNGs, and Complexity Analysis.
4. **Local Compile Check:** Run `pdflatex` twice inside `report/` and inspect `main.pdf` to verify zero errors and that every screenshot renders (no red `[TODO: Add screenshot file]` boxes left).
