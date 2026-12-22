# Translating an arithmetic test through powers of two

## Purpose and intended behavior

Take a running test of 7 − 2 = 5 and turn it into a running test of 128 ÷ 4 = 32. The operands, operation and independently declared answer must change together. Keep the test name and the grouping of its subexpressions. Translate a complete file or refuse the request. Compare the two compiled programs with independent examples and with the exact law.

## Type-system sketch

A source amount counts half units. A target value is a positive power of two and its index counts half units in its exponent. Both indices are exact integers. The intended signatures are `powers : Expression Additive amount → Expression Multiplicative amount` and `logarithms : Expression Multiplicative amount → Expression Additive amount`. The two families have different operations. Addition and multiplication combine indices by addition. Subtraction and division subtract indices. Negation and reciprocal reverse the sign. The two identities have index zero.

A checked row carries an expression and a separately parsed answer with the same index. Any missing operand, inconsistent answer, repeated name, mixed operation or unsupported syntax must fail before writing a response. These proofs describe exact values. No type in the translator asserts that a Float32 can represent every value.

## Runtime and effects

The existing Idriç multi-sed command reads one narrow Icky C program and writes another. The pure traversal must preserve the order of operands. The ICK compiler builds both C files for Linux x86-64. Their binary32 operations, bit captures and independent expectations test the distinction between exact translation and actual machine arithmetic. Use a separate build directory for each executable. Keep the reference answers outside the editor.

## Range check to exercise independently

The optional `powers-exact` command requires an integral exponent in [−149, 127] at every node. The sufficiency argument needs a machine premise about normal and subnormal operations. Test this premise independently in ICK by dividing every pair of finite positive binary32 powers of two, checking each answer against integer bit construction. Record range losses separately even when they round to the expected infinity or zero. This tests the host arithmetic, not the parser. The Idriç replay will compare the entire report with independently counted pairs.

## Idriç attempt and actual run

The executable is [MultiSed.idric](../MultiSed.idric), which delegates these modes to [Powers.idric](../Powers.idric). The [replay program](../../multi-sed-replay/Replay.idric) compiles the source and the actual stdout of each translation, checking the latter against known source bytes first. See the [command records](README.md#commands) and [30 checks](results.tsv).

- Debian 13 x86-64 with glibc 2.41. The Idriç compiler [5601ad395c852602f680c953903ddfb019b6ae7f](https://github.com/isomorphisms/Idric/commit/5601ad395c852602f680c953903ddfb019b6ae7f) used Chez 10.4.1 and the [existing bundle](https://github.com/isomorphisms/Idric/actions/runs/49402284305/artifacts/16813738491). Its inner archive had SHA-256 `c229f27f18fa6748254fda8b12cc99a37f7ce63dbe2552c5f6d9a2ff24fef4c6`.
- [Native ICK build](https://github.com/isomorphisms/ick/actions/runs/45484662509) at [eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede](https://github.com/isomorphisms/ick/commit/eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede) from [part 00](https://github.com/isomorphisms/ick/actions/runs/45484662509/artifacts/14965051230) and [part 01](https://github.com/isomorphisms/ick/actions/runs/45484662509/artifacts/14965300859). The concatenated inner archive had SHA-256 `08fc19e806f8e10fac5d96955b2226577338a9c4f6ee9df357321ece8a9700cb`. Both compiler hashes matched the archive receipt. The installed executable in the extracted stage is `bin/gcc` with SHA-256 `009492538481013f48c8a726a6d857027db7e7c5b995b385ba1124ad6723fe21`. The selected `libexec/gcc/x86_64-pc-linux-gnu/17.0.0/cc1` hash is `8af71b60d0432c2c9e430333df729c84aa39f180aaa3c6fe262e319082848f31`.
- The native test command was `ICK -std=c11 -O2 -fno-fast-math -ffp-contract=off -fno-builtin-exp2f -Wall -Wextra -Werror -IP -x c SOURCE -lm -o EXECUTABLE`, with P as defined in the [commands](README.md#commands), repeated at O0 and O3. This exercises the ICK assignment arrow in [Probe.h](Probe.h) and the multiplication and division glyphs in the translated file. The translator itself ran on Chez. No compiler fallback was used.

## Failure controls

Apply each diff separately with `patch -o NEW_FILE ORIGINAL_FILE < DIFF` to a fresh copy of Powers.idric beside the other editor modules, retaining the original filename. Rebuild the editor and repeat the replay. The observed failure modes differ.

| Deliberate change | What caught it |
| --- | --- |
| [Send subtraction to product](negative/operation.diff) | Idriç refused the incompatible indices for sum and difference. |
| [Print × for a quotient](negative/printing.diff) | Type checking passed. The independent file comparison failed on the first ÷, at UTF-8 byte 86 counting from one. |
| [Bypass the exactness checks](negative/unchecked.diff) | Ordinary translation still worked. The first fractional case exited 0 when the replay required a refusal. |

[Multiplication.c](Multiplication.c) is a frozen capture of the reviewed translation. The smaller [SafeExpected.c](SafeExpected.c) was written separately. The arithmetic expectations include exact powers, ties and explicit observed rounding behavior. Code generation and expectation tables do not share a calculation at replay time.

## Language work and limits

The first literal renderer referred to an unavailable `power` function. A bounded recursion for small positive integer powers sufficed. A later [attempt to extract the root proof by matching on the indexed tree](negative/coverage.diff) failed coverage checking on this compiler. Keeping the root bound alongside the tree in a dependent record let the checker accept the program without relaxing totality. An acceptance test for improvements here is to check those four projection clauses with all constructors, then remove one constructor clause and require a coverage failure. This observation alone does not diagnose a compiler defect.

The proofs cover exact expressions. The program parser accepts a deliberate subset of files. The replay also checked the actual translated bytes and runtime outputs. The older 137 local checks passed separately on this editor build. No ARM or Android execution was performed for this experiment.
