# LeetCode interview print editions

Each category contains exactly 50 distinct Easy or Medium problems. New exercises fill slots left by the Hard problems, with some cross-category overlap where a problem teaches more than one technique. Difficulty labels were checked against the [LeetCode problem catalog](https://leetcode.cn/api/problems/all/). Rank labels identify slots in the category list. Page order can differ from rank order.

<!-- category index -->

## Printing

Print the PDFs on **A4 portrait** at **100% scale**, with long-edge flipping for duplex printing. Each page has two columns. Every problem statement, constraints section, and complete C++20 submission fits together in one column on one page. The PDFs embed Liberation Sans and Liberation Mono. The Word files use explicit page breaks and fixed-width columns. Word pagination can vary with font substitution, and the PDFs are the verified print proofs.

## Solution choices

The collection favors patterns you can derive and explain in an interview, including two pointers, sliding windows, hashing, DFS and BFS, heaps, binary search, and dynamic programming. Repeated problems use the same solution across categories. The original ranks are for reference and do not imply the best study order.

For example, LC 5 and LC 647 use center expansion in O(n²) time and O(1) auxiliary space. LC 279 uses the unbounded coin-change recurrence in O(n√n) time and O(n) space. LC 406 uses a greedy sort and insertion in O(n²) time. LC 94, LC 144, and LC 145 use the same recursive traversal pattern in O(n) time and O(h) stack space. These choices trade some asymptotic performance for a more readily reusable solution.

## Attribution

Statements, constraints, and baseline solutions are adapted from [Doocs LeetCode](https://github.com/doocs/leetcode) and its contributors at commit `d234cf451a6bdf182ef9fccad9071faa7eb9af6b`. This edition modifies selection, some descriptions and solutions, and print layout. The collection and adaptations are distributed under [CC BY-SA 4.0](../docs/REFERENCE_LICENSE.txt), without warranties.

## Rebuild

From this directory, run `python build_interview_editions.py` after installing `../tools/requirements-print.txt`. The build also needs GCC, Poppler (`pdftotext`), and the Liberation fonts. The builder loads the original category Markdown, fills open slots with existing and supplemental problems, and applies the revised submissions in `interview_solutions.cpp`. It checks rendered PDF text and column bounds, Word table structure, and strict C++20 compilation of every printed submission. The layout reports include the added and excluded problem IDs, rewritten solution IDs, and page and column placements. See [the supplemental problems](supplemental_problems.md) for their statements, solutions, and individual source links.
