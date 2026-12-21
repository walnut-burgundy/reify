# Two-word arithmetic test

The input to the repository's integer reference is a pair of low words and a pair of high words. The two exported functions return the upper word of a sum or difference. A change to the low words should be visible in that upper word exactly when a carry or borrow changes.

Keep the existing 233 answers as baseline. In separate copies, replace just the two chain corrections by constant 1, add one no-carry and one no-borrow case, and apply both edits. The changed copies are data for testing how well the oracle distinguishes wrong answers. The unmodified calculation provides the expected results. Compare the actual generated binary files. Also test the paired public export and assembly references, and the literal versus module identity in the compiler's character fixture.

Use the installed Idriç compiler and Chez on Linux x86-64 for the host reference only. Do not attribute host results to the ARM driver, its pinned compiler, the assembly harness or an Android device.

## Observations

The unmodified 233 rows and the forced-chain version agree byte for byte. Two added rows distinguish them. See the root README for the exact results. The source controls for public symbol binding and the four character programs are separate checks. No language change was needed.
