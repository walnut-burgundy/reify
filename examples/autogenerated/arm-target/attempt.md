# Select ARMv7 Thumb or ARM64

## One operation

The old [float32_load_second](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/examples/Operations.idric#L25-L31) takes a caller's buffer and reads element 1. The [original fixture](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/tests/arm/backend_selftest.S#L203-L208) contains the binary32 words for 1, 2 and 4. In the [emitter](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/src/Backend/ARMThumb/Emit.idr#L82-L88) the index is shifted left twice. A change to ARM64 should still select the second word, starting at byte offset 4.

## Type sketch

A target selects the Android ABI, instruction set, ELF identity, ICK driver and flags, and pointer size. The compiler settings come from the two [ICK qualification profiles](https://github.com/isomorphisms/ick/blob/eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede/.github/workflows/android-abi-foundation.yml#L84-L105). Those jobs compiled a C addition function. The original load came from a separate Idriç backend. Here they supply independent target and memory examples for one small plan. There is no claim that ICK accepts Idriç source.

A buffer has three Float32 words. Its budget counts bytes available to that buffer. The budget is an input, independent of architecture. Twelve bytes fit exactly. Eleven cannot hold all three values even though the second value alone would be readable.

A successful edit certifies a relation between the actual input text, the requested target name, the optional byte budget and the output text. The same three validated four-byte words must occur on both sides. Both budgets must fit the buffer. The output must use the requested profile, selected budget and the middle word. The input may belong to either supported profile.

The result of `retarget source name override` has type `Either Text (Change source name override)`. The constructor requires evidence that the source equals one of the two supported renderings and the output equals the rendering for the requested target and budget. `Target "arm64"` has a single constructor, `Arm64`. The optional budget parser has no target argument.

The renderer takes a buffer of three words. Each word retains exactly eight hex digits, including their case. The equation `second_word_law` checks the complete rendering for arbitrary words and budgets on either target. It fixes the offset at four bytes and the loaded value at the middle word. The profile and pointer width come from the target. File input, argument handling and writing stdout are separate.

## Target

Linux x86-64, [Idriç 5601ad3](https://github.com/isomorphisms/Idric/commit/5601ad395c852602f680c953903ddfb019b6ae7f), Chez 10.4.1. Use the [same compiler environment as the other examples](../dispatch-amendment/attempt.md#how-to-replay). No phone or tablet is needed.

## One input, two targets

[Retarget.idric](Retarget.idric) takes a plan, the destination (`arm64` or `thumb2`) and an optional decimal buffer budget in bytes. The [Thumb input](inputs/thumb2.tsv) and [ARM64 input](inputs/arm64.tsv) are independent expected records. Only the first four columns of information below depend on the target.

| Target | ABI | Object | Pointer bytes | Element bytes | Offset | Result |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| Thumb-2 | armeabi-v7a | ELF32 ARM | 4 | 4 | 4 | 2 |
| AArch64 | arm64-v8a | ELF64 AArch64 | 8 | 4 | 4 | 2 |

The three little-endian words are `0000803f 00000040 00008040`. The program selects the eight hex digits for one word. At byte offset 4 it reads `00000040`, the bits of 2.0. At byte offset 8 it would read `00008040`, the bits of 4.0. The payload, index and offset stay fixed when the target changes. The budget describes the caller's buffer alone. It says nothing about physical RAM capacity, stack space or page size.

The input format is a fixed ordered TSV with one LF per row. The parser uses the first two fields to reconstruct the entire candidate input, then checks exact text equality. A change to the third word's encoding can invalidate the input even though the operation reads the second word.

## Verification

[All twelve host cases](results.txt) passed using the [compiled replay](../multi-sed-replay/attempt.md#reproduce). The reverse case uses the actual forward output. Increasing the budget from 12 to 24 changes only that field. Replacing the second value with 5 changes the loaded bytes and keeps the 24-byte budget on ARM64. Both targets refuse an 11-byte budget with empty stdout.

The original seven cases included only one ARM64 request with an explicit budget. Both targets refuse that budget of 11 bytes. The added [ARM64 request with 24 bytes](inputs/roomier-arm64.tsv) succeeds, making the destination observable. A second request restores Thumb and 12 bytes from that actual output. The three new refusal cases cover stale loaded bytes, a non-hex character and a short third word.

[The ARM-state control](inputs/a32.tsv) changes just `-mthumb` to `-marm`. Its ELF32 ARM identity, ABI and pointer size still look plausible. This input is outside the two selected profiles. A32 is a real separate [ICK qualification](https://github.com/isomorphisms/ick/blob/702ccba5bc45e20e48164c7423ef85e1b5457273/qualification/android-boundary/APPLICATION-C.md#L19-L28).

The earlier [Thumb job](https://github.com/isomorphisms/ick/actions/runs/45484662592/job/138767050317) and [ARM64 job](https://github.com/isomorphisms/ick/actions/runs/45484662592/job/138767050205) checked out ICK eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede. The generated ICK driver names and target flags matched the recorded invocations for plain.c, and the ELF classes and machines matched the recorded plain.o headers. The driver name is relative to the ICK build's stage/bin. These earlier jobs supply reference data. This experiment did not produce or run an ARM binary.

## Check the types directly

In a separate fresh directory for each case, append a newline and the named term to a copy of Retarget.idric. Keep that filename. Run the [pinned compiler](../dispatch-amendment/attempt.md#how-to-replay) with `--no-color --check Retarget.idric`. Count a rejection only for the specified type mismatch.

| Term | Observed result |
| --- | --- |
| [Valid ARM64](inputs/valid.term) | Exit 0 for both pointer widths and a Thumb 12 to ARM64 24 edit |
| [Old pointer size](negative/pointer.term) | Exit 1 at the proof that a four-byte pointer fits the selected ARM64 profile |
| [Pointer-sized stride](negative/stride.term) | Exit 1 at the proof that offset 8 equals one Float32 |
| [Insufficient buffer](negative/ram.term) | Exit 1 at the proof that 11 bytes suffice |

## Try to break the implementation

Apply each diff independently to a fresh Retarget.idric, using the file procedure in the [replay notes](../multi-sed-replay/attempt.md#challenge-the-checker). Run the same type check as above before compiling any accepted change.

| Deliberate change | Observed result |
| --- | --- |
| [Select the third word for eight-byte pointers](negative/pointer-load.diff) | Rejected by `second_word_law`. The target with the larger pointer must still select the middle word. |
| [Always print the Thumb profile](negative/stale-profile.diff) | Rejected by `second_word_law`. |
| [Force Thumb inside retarget when given a budget](negative/wrong-target.diff) | Rejected when constructing `Change`. The supplied name can differ from the requested name. |
| [Ignore the budget override](negative/wrong-budget.diff) | Rejected at the proof of the output text. |
| [Exchange the last two words](negative/changed-payload.diff) | Rejected at the proof of the output text. |
| [Force Thumb in the caller](negative/cli-override.diff) | Compiles. The old seven cases pass. The revised replay fails at byte 59 in `arm64-with-budget`, expecting the 6 of arm64 and receiving the e of armeabi. |

The proof concerns a successful call with the arguments it receives. It cannot force the caller to forward the right arguments, guarantee success on good input or establish that a profile's flags match a physical processor. Keep the independent byte comparisons.

## Idriç observations

No fallback was needed. The compiler warned about an implicitly bound `isHexDigit` in the first word type. Qualifying the predicate resolved it. It also could not reduce a formatted offset to a literal string by reflexivity. The equation compares the rendered field with the same decimal formatting applied to the independent constant 4. The host cases check the literal output bytes. No compiler change was required for the example. A focused compiler test could check whether the literal text and the expression `"load_offset\t" ++ show (the Number 4)` are definitionally equal.
