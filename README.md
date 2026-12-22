# 🧗 dsa-journey

> A personal, ever-growing archive of my **Data Structures & Algorithms** journey — daily LeetCode, weekly contests, classic problem sets, competitive-programming judges, structured courses, and a hand-written, reusable C++ algorithm library.

<p align="center">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="LeetCode" src="https://img.shields.io/badge/LeetCode-daily-FFA116?logo=leetcode&logoColor=white">
  <img alt="Codeforces" src="https://img.shields.io/badge/Codeforces-contests-1F8ACB?logo=codeforces&logoColor=white">
  <img alt="Solutions" src="https://img.shields.io/badge/solutions-415%2B-2ea44f">
  <img alt="Daily streak" src="https://img.shields.io/badge/daily%20folders-281-blueviolet">
</p>

---

## ✨ What is this?

This repo is my working notebook for getting good at algorithms — not a polished library, but a **living log** of everything I solve and learn. It has three layers:

1. **Solve** — solutions to problems from LeetCode, Codeforces, CSES, and VNOI (`src/`).
2. **Distill** — after solving enough of a kind, I extract the pattern into a clean, reusable, header-only C++ template (`topics/`).
3. **Study** — structured coursework tracked as git submodules (`courses/`).

Everything is committed with a consistent convention (see [Conventions](#-conventions)) so the git history itself reads like a study diary.

---

## 📊 At a glance

| Metric | Count |
|---|--:|
| Total C++ solutions | **415+** |
| Daily LeetCode folders | **281** (since Nov 2024) |
| LeetCode weekly contests | **9** |
| Codeforces contests | **3** |
| Classic problem topics | **19** |
| Reusable algorithm headers | **28** |

---

## 🗂️ Repository structure

```
dsa-journey/
├── src/                        # Raw solutions, grouped by judge
│   ├── leetcode/
│   │   ├── daily/              # One folder per day: YYYY_MM_DD/
│   │   ├── contests/           # Weekly/biweekly contest sets
│   │   └── problems/           # Curated sets grouped by technique
│   ├── codeforces/contests/    # CF rounds
│   ├── cses/                   # CSES problem set
│   └── vnoi/                   # Vietnamese Olympiad in Informatics
│
├── topics/                     # 📚 Reusable, header-only C++ algo library
│   ├── graph/                  # DSU, MST, shortest path, LCA, matching…
│   ├── tree/                   # Segment/Fenwick/BST/AVL/Trie…
│   ├── string/                 # Hashing, KMP/Z, matching…
│   ├── linear/                 # Stack, queue, sparse table, sqrt-decomp
│   └── arithmetic/             # Number theory / algebra
│
├── courses/                    # 🎓 Structured coursework (git submodules)
│   ├── dsa-mentorship/
│   └── fse13-faang/
│
└── scripts/                    # Tooling (see below)
    ├── leetcode.py
    └── update_readme_stats.py
```

---

## 🧩 The `topics/` library

The part I'm proudest of. Instead of copy-pasting boilerplate every contest, recurring algorithms live here as **generic, header-only** templates you can `#include` and reuse.

| Area | Headers |
|---|---|
| **Graph** | `disjoint_set_union` · `minimum_spanning_tree` · `shortest_path` · `lowest_common_ancestor` · `connectivity` · `topological_sort` · `bipartite_matching` · `traversal` |
| **Tree** | `segment_tree` · `fenwick_tree` · `binary_search_tree` · `avl_tree` · `trie` |
| **String** | `rolling_hash` · `pattern_search` · `string_matching` |
| **Linear** | `stack` · `queue` · `sparse_table` · `sqrt_decomp` |
| **Arithmetic** | `algebra` |

---

## 🏆 Practice by platform

| Platform | Where | Focus |
|---|---|---|
| **LeetCode** | `src/leetcode/` | Daily challenge, weekly contests, topic-grouped classics |
| **Codeforces** | `src/codeforces/contests/` | Competitive rounds |
| **CSES** | `src/cses/` | Problem-set fundamentals (DP, etc.) |
| **VNOI** | `src/vnoi/` | Vietnamese Olympiad in Informatics |

### Classic problem sets (`src/leetcode/problems/`)
Grouped by the technique they teach:

`ad_hoc` · `algebra` · `data_structure_design` · `dp` · `dsu` · `fenwick_tree` · `lca` · `lfu` · `linked_list` · `lru` · `mono_stack_queue` · `mst` · `segtree` · `shortest_path` · `sqrt_decomposition` · `sweep_line` · `traversal` · `trie` · `two_pointers`

---

## 🎓 Courses (git submodules)

Coursework is tracked as independent repositories via git submodules, so clone with `--recursive`:

```bash
git clone --recursive <this-repo-url>
# already cloned?
git submodule update --init --recursive
```

| Submodule | Path |
|---|---|
| DSA Mentorship | `courses/dsa-mentorship` |
| FSE13 · FAANG prep | `courses/fse13-faang` |

---

## 🛠️ Tooling

### `scripts/leetcode.py`
Every LeetCode task in one stdlib-only script, as subcommands:

| Subcommand | What it does |
|---|---|
| `pull <ID>` | Pulls a problem's statement **verbatim** (id → slug → GraphQL) into its solution file as a comment block, so every solution carries the exact problem it solves. |
| `attempt <file>…` | Measures an attempt instead of guessing it: `@created` from the file's birth time, `@time` up to the **first Accepted submission after it** (an older solve of the same problem is ignored), `@wa` = rejected submissions in that window. `--write` records `@status/@time/@wa/@created` in the file. |
| `daily [DATE…]` | Scaffolds `src/leetcode/daily/YYYY_MM_DD/` for each date's daily challenge: repo template, LeetCode's C++ signature and the pulled statement. |
| `unsolved --topics …` | Surfaces **unsolved** problems by topic/keyword (medium/hard), so I can target weak areas instead of picking randomly. Holds the canonical topic vocabulary (`TOPIC_ALIASES`). |
| `feed` | Exports every attempt in the archive (LC id, date, source, topic, metadata) as the JSON feed of the Omnia *cultivation* Anki plugin, plus cached contest ratings and difficulties. Last step of `/commit-progress`. |
| `login` | Refreshes `scripts/.session` (git-ignored), which `attempt` and `unsolved` use to read my account. |

### `scripts/update_readme_stats.py`
Recomputes the numbers and lists in this README (badges, *At a glance*, classic problem sets) from what git actually tracks. Run on every PR, so the README never drifts behind the archive (`--check` only reports).

---

## ⚙️ Building & running

Solutions are self-contained single translation units — compile whichever file you want directly:

```bash
g++ -std=c++17 -O2 -Wall "src/leetcode/daily/2026_07_11/2685. Count the Number of Complete Components.cpp" -o /tmp/sol && /tmp/sol
```

To pull in a reusable header from `topics/`, add its folder to the include path:

```bash
g++ -std=c++17 -O2 -Itopics your_solution.cpp -o sol
```

> `build/` holds local compile artifacts and is git-ignored.

---

## 🧭 Conventions

- **One unit per commit** — a single day / problem / lesson, never a bulk dump.
- **Branch per stream** — daily, contests, reviews, and each course lesson each live on their own `phuc-nguyen/*` feature branch; `master` only ever receives merges.
- **Message = technique index** — every commit names the LC number and the *core idea* (≤ 5–6 words), so `git log` is searchable by algorithm.
- **Solutions are mine** — no co-author trailers; commits are authored solely by me.

---

<p align="center"><i>Solve → distill → reuse. One problem a day. 🚀</i></p>
