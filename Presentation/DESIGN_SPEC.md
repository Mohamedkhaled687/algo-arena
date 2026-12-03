# DESIGN_SPEC.md — Team Presentation Contract

**Binding for all 8 developers. If this file and your taste disagree, this file wins.**
Source of truth for look: `corazzon/pptx-design-styles` → `references/styles.md` → **#07 Swiss International Style**.
Source of truth for files: `build_master_template.py` → `team_master_template.pptx`.

---

## 0. Style decision

**Chosen: 07 · Swiss International Style.** Matrix row "Corporate / Consulting / Finance" lists it; mood "Functional, authoritative, timeless".

| Candidate | Verdict | Why |
|---|---|---|
| **07 Swiss International** | **Chosen** | White ground, strict 12-col grid, one accent, and the spec itself says *avoid decorative or illustrative elements*. That is exactly what a deck of diagrams needs: the style stays out of the way of the figures. |
| 27 Architectural Blueprint | Rejected | Spec mandates **8–12 pt monospace only** and **"avoid color"**. Violates the 14 pt floor and makes the semantic palette impossible. Dark background also washes out on classroom projectors. |
| 13 Monochrome Minimal | Rejected | Spec: *"avoid any color (pure monochrome only)"*, body 11–13 pt. You cannot show a violation edge or a pass state without color. |
| 03 Bento Grid | Rejected | Its five cell colors (coral `#FF6B6B`, teal `#4ECDC4`, yellow `#E8FF3B`…) collide with the diagram semantics: a coral cell next to a red violation edge is ambiguous. |
| 04 Dark Academia | Rejected | Spec: *"avoid modern sans-serif"*, brown/gold palette. Wrong for graph figures. |

### Deviations from `styles.md #07` (deliberate, all documented)
1. **Type sizes raised.** Spec gives body 12–14 pt and labels 9–10 pt. Team floor is **14 pt for everything**, because the room reads from a projector.
2. **Space Mono → Courier New.** Space Mono is the spec's mono. It is not installed on Windows/macOS and PowerPoint substitutes unpredictably, which reflows text. The file ships **Courier New**; install Space Mono only if you accept re-checking every slide.
3. **Surface color.** `#07` has no card color. We reuse its own listed alternate background `#FAFAFA`.
4. **Semantic green / blue / amber are NOT in `styles.md`.** They are additions, contrast-checked by the build script (all ≥ 4.5:1 on both `#FFFFFF` and `#FAFAFA`).
5. **The left red bar is kept** although the generic pptx skill says "no edge stripes". `#07` lists it as a *signature element*; the style spec wins.

---

## 1. Color contract (exact HEX — never eyeball, never add)

| Role | HEX | Origin | Contrast on `#FFFFFF` |
|---|---|---|---|
| Background | `#FFFFFF` | spec | — |
| Surface / card | `#FAFAFA` | spec (alt. bg) | — |
| Primary text | `#111111` | spec | 18.88 |
| Muted text | `#444444` | spec (secondary) | 9.74 |
| Primary accent (chrome, step badges) | `#E8000D` | spec (signal red) | 4.73 |
| Divider / card border | `#DDDDDD` | spec | decorative only |
| Secondary accent | `#111111` | spec — black is the second voice; Swiss has no second hue | 18.88 |

### Diagram-safe semantic sub-palette

| Meaning | Visual | HEX | Contrast (white / surface) |
|---|---|---|---|
| Node: Black | filled circle, white label | `#111111` | 18.88 / 18.09 |
| Node: White | white circle, 2.25 pt `#111111` outline | `#FFFFFF` + `#111111` | — |
| Node: Unassigned | dashed `#444444` outline | `#444444` | 9.74 / 9.33 |
| **Violation / Fail** | red edge 3.5 pt **+ ✕ badge** | `#E8000D` | 4.73 / 4.53 |
| **Valid / Pass** | green **✓ badge** | `#1B7F3B` | 5.07 / 4.85 |
| Alternating edge A | blue 3.5 pt | `#0B5CAD` | 6.67 / 6.39 |
| Alternating edge B | amber 3.5 pt | `#9E5200` | 5.74 / 5.50 |
| Plain edge | 1.75 pt | `#444444` | 9.74 |

**Rules**
- **Never encode meaning by color alone.** Violation = red **and** ✕; pass = green **and** ✓; edge A/B = color **and** must be distinguishable in greyscale (A is cooler/lighter than B; if your diagram depends on telling them apart, also dash B).
- **Red is used for two jobs** (brand chrome and violation). Resolution: inside the **content zone**, red means *violation, nothing else*. Red belongs to chrome (bar, ring, pill border, step numerals on the Task Map) only outside diagrams.
- No gradients, shadows, rounded corners, or any hex not in this table.

---

## 2. Typography

| Level | Font (PowerPoint name) | Size | Weight | Use |
|---|---|---|---|---|
| Cover title | Arial | 54 pt | Bold | A1 only |
| Slide title | Arial | **36 pt** | Bold | one line, ≤ 40 chars, no trailing period |
| Panel heading | Arial | 20–24 pt | Bold | frame titles, card names |
| Body / caption | Arial | **16–20 pt** | Regular | ≥ 16 pt preferred |
| Mono label | **Courier New** (spec: Space Mono) | **14 pt**, 3 pt tracking for ALL-CAPS labels | Regular/Bold | pill, footer, section labels, node numbers |
| KPI value | Courier New | 28 pt | Bold | ≤ 9 characters |
| Command badge | Courier New | 22 pt | Bold | ≤ 36 characters |

- **Floor: 14 pt. Nothing smaller, anywhere.** The build script raises an error below 14 pt.
- Two families only (Arial + mono), per spec ("no more than 2 fonts").
- Cross-platform: Arial and Courier New ship with Windows and macOS Office. Rendering checks here use Liberation Sans / Liberation Mono (metric-compatible) — **not real PowerPoint**; see §8.
- Left-align everything except the cover circle contents, ring numbers, and arrows.
- Never use autofit/shrink-on-overflow. If it doesn't fit, cut words.

---

## 3. Grid, margins, chrome

Canvas **13.333 × 7.5 in (16:9)**. All coordinates in inches, origin top-left.

| Element | x | y | w | h |
|---|---|---|---|---|
| Left red bar (layout) | 0 | 0 | 0.11 | 7.5 |
| **Progress Pill** (top-right) | 8.633 | 0.35 | 4.00 | 0.40 |
| **Title** (placeholder) | 0.70 | 0.95 | 11.933 | 0.80 |
| Title rule (layout) | 0.70 → 12.633 | 1.85 | — | 1.5 pt `#DDDDDD` |
| **Content zone** | 0.70 | 2.10 | 11.933 | 4.50 (ends 6.60) |
| Footer text (layout) | 0.70 | 6.86 | 8.00 | 0.32 |
| Slide-number ring (layout) | 12.18 | 6.80 | 0.45 | 0.45 |

- **12-column grid:** margins L/R 0.70, gutter 0.20, column width 0.811.
- **Safe margin 0.5 in minimum for content.** Nothing in the content zone crosses x = 0.70 or 12.633, or y = 6.60.
- **Pill text format (exact):** `Task X / 8 · Technique`, Courier New 14 pt bold, red 1.5 pt outline, white fill, square corners. **Technique label ≤ 18 characters** (script asserts it).
- Chrome (bar, rule, footer, ring + auto slide number) lives in the **slide layouts**, not on slides. You cannot nudge it by accident; do not copy it onto slides.
- Layouts shipped: `Swiss Content` (title + rule + chrome) and `Swiss Free` (chrome only; cover). All PowerPoint default layouts were deleted on purpose.

---

## 4. The six archetypes

Every slide of yours must be one of these. Duplicate the sample slide, replace content, keep boxes. **Coordinates are binding.**

### A1 · Team Title / Cover — layout `Swiss Free` — owner: Presenter 1 only
| Element | x | y | w | h | Spec |
|---|---|---|---|---|---|
| Kicker | 0.70 | 1.00 | 7.0 | 0.35 | mono 14, muted |
| Title | 0.70 | 2.00 | 7.4 | 2.30 | Arial Bold 54, ≤ 2 lines |
| Subtitle | 0.70 | 4.55 | 7.4 | 0.50 | Arial 20 muted |
| Meta line | 0.70 | 5.55 | 8.5 | 0.40 | mono 14 |
| Circle (signature) | 8.75 | 1.55 | 3.9 | 3.9 | red 3 pt outline, big numeral |

### A2 · Task Intro / Problem Visual — layout `Swiss Content`
| Element | x | y | w | h |
|---|---|---|---|---|
| Input diagram panel | 0.70 | 2.10 | 7.40 | 4.50 |
| Constraint chip ×3 (stacked, gap 0.30) | 8.40 | 2.10 / 3.70 / 5.30 | 4.233 | 1.30 |
- Chip = one mono 24 pt value (≤ 14 chars) + one 16 pt caption (≤ 4 words). **Exactly 3 chips or fewer.** No paragraph text.

### A3 · Technique & Core Insight — layout `Swiss Content`
| Element | x | y | w | h |
|---|---|---|---|---|
| "Naive fails" panel | 0.70 | 2.10 | 5.50 | 4.50 |
| Arrow (3 pt, `#111111`) | 6.40 → 6.93 | 4.35 | — | — |
| "Chosen paradigm" panel | 7.133 | 2.10 | 5.50 | 4.50 |
- Panel header: ✕ icon + `NAIVE · O(...)` / ✓ icon + `CHOSEN · O(...)`, mono 14 bold. Diagram area y 2.80–5.90. Caption: **one line, ≤ 6 words**, Arial 18 bold at y 6.05.
- Left panel must show *how* naive fails (red ✕ on a concrete spot), not just say so.

### A4 · Step-by-Step Algorithm / Proof Visual — layout `Swiss Content`
| Element | x | y | w | h |
|---|---|---|---|---|
| Frame ×3 | 0.70 / 4.878 / 9.056 | 2.10 | 3.578 | 3.20 |
| Arrows between frames | gap 0.60 | 3.70 | — | — |
| State bar (legend + invariant) | 0.70 | 5.50 | 11.933 | 1.10 |
- Frame = numbered badge + ≤ 2-word title + one diagram. **3 frames maximum.** Legend lists only colors you actually used. Invariant: **one sentence ≤ 14 words**, Arial 16.

### A5 · Complexity & Verification — layout `Swiss Content`
| Element | x | y | w | h |
|---|---|---|---|---|
| KPI card ×4 | 0.70 + i·3.033 | 2.10 | 2.833 | 2.30 |
| Verification label | 0.70 | 4.70 | 4.0 | 0.30 |
| Check rows ×3 (pitch 0.50) | 0.70 | 5.15 / 5.65 / 6.15 | 11.933 | 0.40 |
- KPI: mono 14 label · mono 28 bold value (≤ 9 chars) · Arial 16 caption (≤ 6 words). **No code, no pseudocode, no derivations.** Bounds must be tight (Θ where you can prove it, O only where you cannot).
- Verification rows: green ✓ + ≤ 7 words, **only claims you actually tested.** If you didn't test it, the row doesn't exist.

### A6 · Demo Transition / Live Demo Card — layout `Swiss Content`
| Element | x | y | w | h |
|---|---|---|---|---|
| Command badge (`#111111`) | 0.70 | 2.10 | 7.60 | 1.30 |
| "WATCH FOR" label | 0.70 | 3.70 | 4.0 | 0.30 |
| Watch items ×3 (pitch 0.78) | 0.70 | 4.15 / 4.93 / 5.71 | 7.6 | 0.50 |
| LIVE circle (timer) | 9.05 | 2.15 | 3.30 | 3.30 |
| Driver line | 8.60 | 5.85 | 4.033 | 0.35 |
- Command is **typed and tested beforehand** in a second terminal; the slide shows what will be run.
- Plus a shipped **Task Map** slide (4×2 cells, `Swiss Content`) — owner Presenter 1.

---

## 5. Anti-Bloat & Timing Charter

### Hard limits (reviewer rejects the slide, no negotiation)
| Rule | Limit |
|---|---|
| Slides per task | **4 max** (A2, A3, A4, A5 once each). Fewer is fine and encouraged. |
| Idea per slide | **One.** If you need "and", it's two slides — or one cut. |
| Title | ≤ 40 chars, ≤ 7 words, states the point |
| Non-diagram words per slide (excl. title, pill, footer) | **≤ 25** |
| Bullets / chips / check rows per slide | **≤ 3**, **≤ 8 words each** |
| Diagram labels | ≤ 3 words |
| Nodes / elements per diagram | ≤ 8 |
| Animations / transitions | **None** (they break on merge and eat time) |
| **Source code, pseudocode, identifiers, function names** | **Zero** (course rule). Complexity notation and a single inline formula are fine. |
| Images / screenshots | None (diagrams are native shapes) |
| Speaker notes | Required: time budget + the 1 sentence to say |

### Time allocation (total 20:00)
| Segment | Owner | Time |
|---|---|---|
| Cover + Task Map | P1 | 0:45 |
| Task 1–8 | each dev | **1:45 × 8 = 14:00** |
| Live demo | assigned driver | 2:30 |
| Close | P1 (reuse A1) | 0:45 |
| **Content subtotal** | | **18:00** |
| Hand-off buffer (8 × 0:15) | — | **2:00** |
| **Total** | | **20:00** |

Per-task split of 1:45: **A2 0:20 · A3 0:30 · A4 0:40 · A5 0:15.**
Zero slack inside your slot. Going over by 20 s costs the next person 20 s; the buffer covers hand-offs only, not overruns.

---

## 6. Workflow so 8 decks merge into one

1. Copy `team_master_template.pptx`; **never** create a deck from PowerPoint's default template.
2. Keep your slides on the two shipped layouts. Duplicate the sample archetype slide, then edit.
3. Replace `Task 1 / 8 · Technique 1` with your own number and technique (≤ 18 chars).
4. Do not alter layouts, theme colors, theme fonts, or chrome.
5. Merge with *Home → New Slide → Reuse Slides* from each dev's file, **"Keep source formatting" OFF** — identical layouts then collapse into one.
6. Lead edits `TASKS` in `build_master_template.py` and rebuilds, so agenda/pill names stay consistent.

## 7. Merge gate (lead checks before the rehearsal)
- [ ] Every slide uses `Swiss Content` or `Swiss Free`; layout list shows exactly those two
- [ ] Only HEX values from §1 appear (search Selection Pane / format painter)
- [ ] Nothing under 14 pt; no autofit shrink
- [ ] Pill present and correct on every non-cover slide; slide numbers contiguous
- [ ] No code/pseudocode on any slide
- [ ] Timed dry-run ≤ 18:00 content, 8 × ≤ 1:45
- [ ] Colorblind/greyscale print test of every diagram slide

## 8. Known limits (don't discover these on presentation day)
- **Verified in LibreOffice, not PowerPoint.** Fonts render via Liberation metrics, which match Arial/Courier New, but open the file in real PowerPoint before the merge.
- **~35 slides in 20 minutes ≈ 34 s per slide.** That is fast. It only works because each slide is one glance. If a dev needs 4 slides to explain a task, the task isn't understood yet.
- Sample diagram content (a BFS 2-colouring graph) is **illustrative only**; it is not one of your 8 tasks.
- Colour-only distinction of edge A/B fails for some viewers; use dashes on B if that distinction carries meaning.
