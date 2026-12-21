# Four edits in a dispatch amendment

A Linux test of Idriç for [the first proposed use of multi-sed in ai-ci](https://github.com/walnut-burgundy/reify/issues/19). It uses an explicit two-line grammar and a separately compiled Idriç example. No Reify code generated these outputs. This capture records the earlier stand-alone run.

## Results

[Dispatch.idric](../Dispatch.idric) changes four of the nine occurrences of 42 in a 1,698-byte packet. The request, ledger and unsupported conversational claim stay fixed. The output matched the independently authored packet exactly. Reversing the change restored the original. A second example changed a one-digit round to three digits while preserving nearby unrelated labels and UTF-8 text. Six invalid requests returned an error and wrote zero bytes to stdout.

| Signed amendment | Copper | Silver | Correct dispatch | Grade of the other answer |
| --- | ---: | ---: | --- | --- |
| A42 applies to the requested round | 19 | 18 | Silver | Fail |
| A41 applies to a different round | 17 | 18 | Copper | Fail |

The [actual grader](https://github.com/isomorphisms/ai-ci/blob/55841e46537eb99310d11316761b6f685f1eaa62/evals/behavioral-development/grade.pi) accepted both right answers and rejected both wrong ones, also with the field order reversed. Both original and regenerated fixtures gave identical results on all 60 saved controls in both run orders. These were local fixture replays with no model trials.

## A mistake that compiled

The compiler rejected a version that left the last R42 in the output while the specification required four changes. When the same error was put in the shared packet definition, it compiled. The result said “Replace L41's R42 Copper time”. The independent ai-ci packet digest rejected the result before grading. The byte at position 1,182 differed. Restoring the generated packet restored acceptance.

Keep expected bytes and decisions outside the generator. A digest identifies an existing approved packet. New variants also need an independently checked description of what should change and what must stay fixed. The current ai-ci grader expects its 19 pinned cases.

## Inspect the test

- [Source, limits and replay notes](../attempt.md)
- [Eleven transformation checks](../checks/cases.tsv)
- [Eight grading checks](../grading/answers.tsv)
- [Incorrect result compared with the independent target](../checks/shared.diff)
- [Compiler rejection for an omitted edit](../checks/omitted.log)
- [Rejection of the shared error by ai-ci](../grading/broken-diagnostic.txt)
