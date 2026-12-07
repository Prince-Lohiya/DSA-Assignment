# AI Usage Log (`AI_LOG.md`)

**Course:** Data Structures and Applications  
**Project:** Hospital Triage
**AI Tool Used:** Claude

---

## 1. Key Prompts Used

| # | Prompt Summary | Purpose |
|---|---|---|
| 1 | "Can we use a Min Heap in our existing implementation?" | Explore whether a Min Heap is suitable for the current problem and whether it can improve the efficiency of operations. |
| 2 | "Explain how a Min Heap can be integrated into our existing code." | Understand the implementation approach, heap operations, and integration with the existing data structure. |
| 3 | "How can we enhance the existing code?" | Identify possible improvements in code structure, efficiency, readability, and functionality. |
| 4 | "Analyze our existing code and suggest improvements without changing its core functionality." | Review the implementation and identify bugs, redundant operations, and optimization opportunities. |
| 5 | "Suggest additional features and test cases to make our project more efficient and reliable." | Improve project quality through additional functionality and systematic testing. |

---

## 2. What AI Assisted With

1. **Data Structure Evaluation**
   - Explained the working principles of a Min Heap.
   - Discussed its suitability for the existing project.
   - Compared Min Heap operations with the existing data structure.
   - Explained insertion, deletion, and minimum-element retrieval.

2. **Algorithm Optimization**
   - Identified opportunities to improve time complexity.
   - Suggested appropriate data structures for frequently performed operations.
   - Explained possible trade-offs between implementation complexity and performance.

3. **Code Enhancement**
   - Suggested improving code modularity and readability.
   - Recommended separating functions into logical modules.
   - Suggested better input validation and error handling.
   - Recommended avoiding unnecessary computations and repeated operations.

4. **Testing and Reliability**
   - Suggested additional test cases.
   - Recommended testing empty inputs, duplicate values, and boundary conditions.
   - Suggested validating the correctness of individual data structure operations.

---

## 3. What Our Team Reviewed, Changed, or Fixed

- Reviewed the AI-generated suggestions before applying them.
- Evaluated whether Min Heap was appropriate for the project's actual requirements.
- Compared the proposed approach with the existing implementation.
- Reviewed the time and space complexity of the suggested operations.
- Modified the code based on the project's requirements.
- Verified that the original functionality remained intact after improvements.
- Tested the updated implementation using different input cases.

---

## 4. Min Heap Evaluation

The Min Heap approach was explored as a possible enhancement to the existing implementation.

**Important considerations:**

- A Min Heap provides O(1) access to the minimum element.
- Insertion takes O(log n).
- Extracting the minimum element takes O(log n).
- Building a heap from an existing collection can take O(n).

The team considered whether these operations would provide a meaningful advantage for the project's requirements.

A Min Heap was considered an optional optimization rather than an automatic replacement for the existing data structure.

---

## 5. Final Observations

AI was used as a supporting tool for understanding data structures, exploring optimization possibilities, reviewing implementation approaches, and identifying potential enhancements.

The final implementation decisions were based on the project's requirements, data structure suitability, algorithmic complexity, and testing results.

**Note:** AI-generated suggestions were treated as recommendations and required manual review and verification before implementation.

---

# AI Usage Log — Session 2 (Testing Utilities, Structure & UI Enhancements)

**Course:** Data Structures and Applications  
**Project:** Hospital Triage  
**AI Tool Used:** Antigravity (Gemini)

---

## 1. Key Prompts Used

| # | Prompt Summary | Purpose |
|---|---|---|
| 1 | "Read the instructions in `ai-context/` and implement the 'Add Randomized Patient' feature." | Generate realistic test patients with weighted age/priority distributions and unique IDs without modifying heap logic. |
| 2 | "Structure the files into proper folders via a plan in `ai-context/`." | Reorganize the flat repository into `include/`, `src/`, and `build/` directories with updated `Makefile` and docs. |
| 3 | "Review `README.md` after merge conflict resolution and update stale references." | Ensure no conflict markers remained and align inline paths (`include/config.h`, `src/randgen.c`) with the new folder structure. |
| 4 | "Replace the `TRIAGE` title with a blocky logo and suggest extra UI/UX ideas." | Upgrade the startup banner to a solid ANSI-Shadow block logo and brainstorm DSA-showcase UI improvements. |
| 5 | "Add the small-heap tree view (with large-heap array fallback), status bar, batch random admit, boxed tables, and cancelable prompts." | Make the min-heap structure visual for small heaps (`<= 15`) and improve overall console usability. |
| 6 | "Keep the logo from reloading after each operation so only the bottom part refreshes." | Reduce terminal flicker and keep the `TRIAGE` header pinned using ANSI cursor positioning and scroll regions. |
| 7 | "Make the whole UI vaporize when exiting." | Add a non-blocking dissolve animation on exit before restoring the user's terminal. |
| 8 | "Can the terminal background be changed?" | Explore OSC 11 and ANSI true-color fill trade-offs (exploratory only; experimental theme changes were reverted). |

---

## 2. What AI Assisted With

1. **Testing & Data Generation**
   - Implemented `randgen.c` and `randgen.h` with `randInit()` and `randomPatient(Heap *h)`.
   - Built Windows-safe 30-bit `randRange()` (combining two `rand()` calls to exceed `RAND_MAX = 32767`), cumulative `weightedPick()`, unique ID generation with linear-scan fallback, diverse ASCII `"First Last"` names, weighted age bands, and weighted triage priorities.
   - Compiled and ran a temporary 10,000-patient statistical verification harness to confirm distributions, ID uniqueness, and min-heap ordering.

2. **Project Structure & Build System**
   - Authored `ai-context/folder-structure-plan.md` and reorganized headers into `include/` and sources into `src/` using `git mv` to preserve history.
   - Updated `Makefile` with `-Iinclude`, a `build/` intermediate directory for `.o` and `.d` files, and cross-platform `mkdir`/`clean` rules for Windows (`cmd.exe` / `mingw32-make`) and POSIX shells.
   - Updated `.gitignore` (`build/`, `ai-context/`) and `README.md` structure and build instructions.

3. **UI/UX Enhancements & Terminal Graphics**
   - Replaced the ASCII outline title with a 6-row solid blocky `TRIAGE` logo and made `gradientLine()` UTF-8 codepoint-aware so multi-byte characters stay intact.
   - Added `printStatusBar()` above the menu showing the queue capacity bar, `Next:` patient preview, and `P1`–`P5` priority counts.
   - Upgraded `printHeader()`, `printPatient()`, and added `printTableFooter()` for rounded box-drawing tables with automatic name truncation (`22` characters) to keep borders aligned.
   - Added `printHeapTree()` to render a centered binary tree for heaps up to `15` nodes, falling back to the original array print with an explanatory notice for larger heaps.
   - Added cancelable integer/name input helpers (`readIntCancel`, `readIntDefault`, `readNameCancel`) and batch count support in Option `9`.
   - Added `clearBody()` using ANSI scroll regions (`\033[<top>;<rows>r`) so only the lower body refreshes between operations, and `vaporizeExit()` to dissolve screen content before leaving the alternate screen.

---

## 3. What Our Team Reviewed, Changed, or Fixed

- Reviewed the `ai-context/` specifications and code changes across each stage before committing.
- Resolved merge conflicts in `README.md`, committed verified baseline builds, and requested inline path cleanups where needed.
- Rebuilt `triage.exe` locally after resolving a running-process file lock during an earlier build check.
- Verified that `heap.c`, `heap.h`, and the `Patient` struct remained unchanged so all UI/UX additions stayed decoupled from the core min-heap DSA logic.
- Reviewed experimental terminal background/theme changes and decided to undo them, keeping the clean original color scheme.

---

## 4. Implementation & Constraint Considerations

The new testing, structural, and terminal UI additions were designed to showcase the min-heap without altering its algorithms or breaking cross-platform terminal compatibility.

**Important considerations:**

- `src/randgen.c` constrains generated IDs to `1–99999` with up to `1,000` random retries and a linear-scan fallback so ID generation cannot loop indefinitely as the queue approaches `MAX` (`100`).
- `printHeapTree()` renders the binary tree only when `h->size <= 15` (`TREE_MAX_NODES`) so a 4-level tree (`<= 8` leaves) fits cleanly inside standard 80-column terminals, falling back to the array view for larger heaps.
- `clearBody()` sets an ANSI scroll region from `BODY_TOP_ROW` to the terminal height so long tables do not scroll the `TRIAGE` banner off-screen.
- `vaporizeExit()` checks for an interactive console (`GetConsoleMode` / `isatty`) so the dissolve animation runs for interactive users while piped or scripted runs exit immediately.

---

## 5. Final Observations

AI assisted with rapid prototyping of testing utilities (`randgen`), repository organization (`include/` / `src/` / `build/`), and terminal UI/UX polish while leaving the core binary min-heap implementation untouched.

All retained additions were compiled cleanly under `-Wall -Wextra -Wpedantic -O2` and verified interactively.

**Note:** Experimental changes that did not fit the desired look (such as full terminal background recoloring) were manually reverted rather than committed.
