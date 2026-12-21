# Swap the roles of two Android builds

## Question

Can the same rejection hide a broken generator? The [Grease acceptance fixture](https://github.com/isomorphisms/ai-ci/blob/787130b098b503451f9fb87416b42f734efd843d/tests/grease-plan/check.pi#L157-L184) changes one target value. Compare that case with an actual exchange of the two roles, and hold approval fixed.

## Type-system sketch

Use a finite reading with two assignments. Either the A1 is primary and the C67 is the companion, or the reverse holds. Each device has a specific ABI in the pinned Cat Food policy. The layout keeps the original rows in order. Rendering an assignment fills the four role fields, leaving the rest of the layout alone.

For a given source text, a successful Exchange must carry a layout, an assignment reproducing the exact source, and a result equal to the rendering for the other assignment. The pure operation maps a source to either a reason or this evidence. A separate action reads one local file, runs the pure operation and emits one plan on success. A refusal writes only a diagnostic.

The two readings must be inverses. A different row order must commute with the change. Missing or repeated keys, an unrecognized device pair, a mismatched ABI or an unsupported text format must yield no plan. Approval belongs to the independent A1 controller. An internally coherent exchange can and should fail that check.

## Execution target

Use the same Linux x86-64 Idriç compiler and Chez runtime as the [dispatch experiment](../dispatch-amendment/attempt.md). This test needs text and file I/O, decidable text equality and no device access. It does not send a build request. It assumes ordinary UTF-8 TSV with an LF at the end of every row.

## What ran

[Swap.idric](Swap.idric) compiled with Idriç 5601ad395c852602f680c953903ddfb019b6ae7f and Chez 10.4.1. An initial layout error at a conditional was corrected before execution. No fallback was used. The local [replay](../multi-sed-replay/attempt.md) compared the exact output with the independently specified [swap](inputs/swapped.tsv), checked the inverse, repeated both with interleaved rows, and preserved decoy strings in a request identifier. Partial, duplicate, missing and unterminated inputs all produced an error and no plan.

The input scanner checks schema, column count, unique keys and presence of all four fields. Equality evidence connects the source to a rendering and the output to the opposite rendering. The scanner's checks are runtime obligations. The type by itself does not certify the role definitions, the physical devices or the external policy. Other keys are opaque, including the synthetic [sentinel](inputs/sentinel.tsv) used to test preservation. This is a bounded exchange of two assigned devices, not a validator for arbitrary build plans.

## Test the generated proposals with ai-ci

1. Use the [pinned revisions](checks/pins.tsv) and the [Grease plan workflow](https://github.com/isomorphisms/ai-ci/blob/787130b098b503451f9fb87416b42f734efd843d/.github/workflows/grease-plan.yml). Run the upstream validation step on Linux with its checked Ithon frontend. Kitchen produced [the baseline](inputs/baseline.tsv). All 46 original checks passed.
2. In a temporary copy of the test, apply [the first patch](checks/grease-plan.patch) to tests/grease-plan/check.pi. In a fresh directory put baseline.tsv, partial.tsv and reordered.tsv from inputs. Capture the compiled swap program's stdout on baseline.tsv as swapped.tsv, keeping the independent inputs/swapped.tsv elsewhere. The patch uses the parent of the output directory supplied to the workflow's final test invocation. Use a fresh child for that output. The harness rebuilds the handoff after each edit and uses local simulated sinks. Compare the last nine rows of the [full table](checks/consumer.tsv) with the [independent expectations](checks/expected.tsv).
3. Compile the [target-only change](negative/target-only.diff) in a separate copy as described in the replay notes. Repeat step 2 with its actual stdout in the swapped.tsv slot. The faulty output matched [partial.tsv](inputs/partial.tsv) and differed from [swapped.tsv](inputs/swapped.tsv) in [three fields](checks/difference.diff). The [hashes](checks/generators.tsv) cover the two distinct plans and two identical results.tsv files, each with a header and 55 rows.
4. Apply [the second patch](checks/restore-model.patch) after the first in that disposable test. Repeat both trials into fresh child directories. The first 55 results remained identical. The real swap passed both added checks. The faulty program failed check 56 because restoring the name alone returned the exact baseline. See the [observations](checks/after-repair.tsv). The seventh column counts simulated dispatches. No real messages, builds or device actions took place.

A first scratch version of the extra Ithon check failed static checking because a count lacked an explicit numeric type. The recorded patch makes that conversion explicit. The patches exercise the pinned test in isolation. They make no change to the running ai-ci workflow.
