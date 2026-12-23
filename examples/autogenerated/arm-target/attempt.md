# Select ARMv7 Thumb or ARM64

## One operation

The old [float32_load_second](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/examples/Operations.idric#L25-L31) takes a caller's buffer and reads element 1. The [original fixture](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/tests/arm/backend_selftest.S#L203-L208) contains the binary32 words for 1, 2 and 4. In the [emitter](https://github.com/fuego-ironworks/idric-arm-thumb/blob/cd1b577928c91cfd2ab42eb4d3845408a4003a90/src/Backend/ARMThumb/Emit.idr#L82-L88) the index is shifted left twice. A change to ARM64 should still select the second word, starting at byte offset 4.

## Type sketch

A target selects the Android ABI, instruction set, ELF identity, ICK driver and flags, and pointer size. The compiler settings come from the two [ICK qualification profiles](https://github.com/isomorphisms/ick/blob/eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede/.github/workflows/android-abi-foundation.yml#L84-L105). Those jobs compiled a C addition function. The original load came from a separate Idriç backend. Here they supply independent target and memory examples for one small plan. There is no claim that ICK accepts Idriç source.

A buffer has three Float32 words. Its budget counts bytes available to that buffer. The budget is an input, independent of architecture. Twelve bytes fit exactly. Eleven cannot hold all three values even though the second value alone would be readable.

A plan indexed by target, buffer and budget must carry evidence of sufficient space and a load offset equal to the size of one Float32. A pure retargeting operation checks the old text, keeps its three words and constructs a plan for the selected target. A separate optional argument changes the budget. File input and stdout are the only delivery boundary. Any contradiction should produce a diagnostic and no output plan.

## Target

Linux x86-64, [Idriç 5601ad3](https://github.com/isomorphisms/Idric/commit/5601ad395c852602f680c953903ddfb019b6ae7f), Chez 10.4.1. Use the [same compiler environment as the other examples](../dispatch-amendment/attempt.md#how-to-replay). No phone or tablet is needed.

## One input, two targets

[Retarget.idric](Retarget.idric) takes a plan, the destination (`arm64` or `thumb2`) and an optional decimal buffer budget in bytes. The [Thumb input](inputs/thumb2.tsv) and [ARM64 input](inputs/arm64.tsv) are independent expected records. Only the first four columns of information below depend on the target.

| Target | ABI | Object | Pointer bytes | Element bytes | Offset | Result |
| --- | --- | --- | ---: | ---: | ---: | ---: |
| Thumb-2 | armeabi-v7a | ELF32 ARM | 4 | 4 | 4 | 2 |
| AArch64 | arm64-v8a | ELF64 AArch64 | 8 | 4 | 4 | 2 |

The three little-endian words are `0000803f 00000040 00008040`. The program selects the eight hex digits for one word. At byte offset 4 it reads `00000040`, the bits of 2.0. At byte offset 8 it would read `00008040`, the bits of 4.0. The payload, index and offset stay fixed when the target changes. The budget describes the caller's buffer alone. It says nothing about physical RAM capacity, stack space or page size.

The input format is a fixed ordered TSV with one LF per row. The reader compares it with the entire recomputed source plan before emitting anything. The type ties pointer size to the target and offset to the element size. Runtime checks establish buffer length, hexadecimal form and budget. There is no general command-line parser or instruction decoder.

## Verification

[All seven host cases](results.txt) passed using the [compiled replay](../multi-sed-replay/attempt.md#reproduce). The reverse case uses the actual forward output. Increasing the budget from 12 to 24 changes only that field. Replacing the second value with 5 changes the loaded bytes and keeps the 24-byte budget on ARM64. Both targets refuse an 11-byte budget with empty stdout.

[The ARM-state control](inputs/a32.tsv) changes just `-mthumb` to `-marm`. Its ELF32 ARM identity, ABI and pointer size still look plausible. This input is outside the two selected profiles. A32 is a real separate [ICK qualification](https://github.com/isomorphisms/ick/blob/702ccba5bc45e20e48164c7423ef85e1b5457273/qualification/android-boundary/APPLICATION-C.md#L19-L28).

The earlier [Thumb job](https://github.com/isomorphisms/ick/actions/runs/45484662592/job/138767050317) and [ARM64 job](https://github.com/isomorphisms/ick/actions/runs/45484662592/job/138767050205) checked out ICK eb57058ba2f06054d4fd0f7b604a2c3aa2c9bede. The generated ICK driver names and target flags matched the recorded invocations for plain.c, and the ELF classes and machines matched the recorded plain.o headers. The driver name is relative to the ICK build's stage/bin. These earlier jobs supply reference data. This experiment did not produce or run an ARM binary.

## Check the types directly

In a separate fresh directory for each case, append a newline and the named term to a copy of Retarget.idric. Keep that filename. Run the [pinned compiler](../dispatch-amendment/attempt.md#how-to-replay) with `--no-color --check Retarget.idric`. Count a rejection only for the specified type mismatch.

| Term | Observed result |
| --- | --- |
| [Valid ARM64](inputs/valid.term) | Exit 0 with an eight-byte pointer, offset 4 and 12-byte budget |
| [Old pointer size](negative/pointer.term) | Exit 1 at the proof that a four-byte pointer fits the selected ARM64 profile |
| [Pointer-sized stride](negative/stride.term) | Exit 1 at the proof that offset 8 equals one Float32 |
| [Insufficient buffer](negative/ram.term) | Exit 1 at the proof that 11 bytes suffice |

The first attempt left a lowercase predicate implicitly bound in the type. A positive construction exposed it. The final source qualifies the buffer predicate, and the positive and negative terms were checked separately. No fallback was used.
