# Can the numerical rotation test detect wrong evaluation order?

The two original planes have disjoint axes. A wrong order of function composition commutes for this pair. Keep the entire repository test and change the forward evaluator alone in a private second copy. Repeat with one extra check. Keep the quarter turn, the rank and the frame. Add a second rotation of axes 1 and 127 with cosine 3/5 and sine 4/5. On input 5 times basis vector zero, assert the exact forward image, 3 times basis vector one plus 4 times basis vector 127. The other order would return 5 times basis vector one.

Use the existing apply_exact verifier with exact coordinates under the host Idriç compiler. Only a failure at the added image check distinguishes this error. The separate compiler export, numerical GPU and machine backend paths are outside this experiment.

## Observations

Idriç 5601ad3 on Linux x86-64 with Chez compiled each copy. Both original-suite runs returned 0 with identical output. Adding the intersecting case returned 0 on the unmodified evaluator and 1 at the added assertion on the reversed version. No alternative compiler or new language feature was needed. This test covers the evaluator in the named library, separate from any compiled graph representation.
