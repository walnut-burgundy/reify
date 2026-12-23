# Can Idriç check a change to one dispatch amendment?

## Purpose and intended behavior

This is a separate language probe for [ai-ci issue 406](https://github.com/isomorphisms/ai-ci/issues/406) and [Reify issue 19](https://github.com/walnut-burgundy/reify/issues/19). This standalone example predates the shared replay. It does not invoke the provisional arrow syntax in the shark sketch. Given a packet and two round numbers, move just the signed amendment between the rounds. The user request and ledger stay fixed.

## Type-system sketch

The accepted reading is supplied. In the one supported two-line record, the amendment identifier, header round, ledger reference and instruction round all carry the same digits. Take the surrounding lines from the source. Use one rendering function for this grammar, with a parameter for those four occurrences. The signed record in this exercise is fictional.

A successful Change source old new contains the surrounding lines and evidence that the source equals the reconstructed packet for old and the result equals the same packet for new. A pure operation takes the source and both rounds and returns a checked value or refuses. A separate action reads a file and writes the result once to standard output after checking. Missing, inconsistent or ambiguous amendments must produce no packet. For inputs within the grammar, reversing the change should restore every byte.

The target is Linux x86-64 with the Idriç Chez backend. The probe uses text I/O, line splitting, concatenation and decidable equality. It assumes UTF-8 text with LF line endings and a final newline. It does not infer the reading, verify signatures, implement general span selection or guarantee transactional writes to storage.

## Idriç attempt

The source is Dispatch.idric. Compiler source revision [5601ad3](https://github.com/isomorphisms/Idric/commit/5601ad395c852602f680c953903ddfb019b6ae7f) and [Linux compiler package](https://github.com/isomorphisms/Idric/actions/runs/49402284305/artifacts/16813738491) use Chez 10.4.1. The [ai-ci packets and grading controls](https://github.com/isomorphisms/ai-ci/tree/55841e46537eb99310d11316761b6f685f1eaa62/evals/behavioral-development) supply independent expected outputs.

## How to replay

Use the Linux x86-64 compiler package linked above. The inner archive tm-idric-linux-x86_64.tar.gz had SHA-256 c229f27f18fa6748254fda8b12cc99a37f7ce63dbe2552c5f6d9a2ff24fef4c6. In these command records, B denotes the absolute path of its extracted tm-bundle directory. E denotes the absolute path of this example in this repository. The package, compiler and generated binaries are external to the source tree.

| Environment variable | Value used for compilation and execution |
| --- | --- |
| PATH | B/runtime/bin followed by /usr/bin and /bin |
| SCHEMEHEAPDIRS | B/runtime/lib/csv10.4.1/ta6le |
| IDRIS2_PREFIX | B/compiler |
| LD_LIBRARY_PATH | B/compiler/app |
| CHEZ | B/runtime/bin/scheme |

The working directory was E, with a fresh bin directory. The compiler invocation was `B/runtime/bin/scheme --script B/compiler/app/idris2.so --cg chez --output-dir E/bin -o dispatch Dispatch.idric`. The first invocation was `E/bin/dispatch E/inputs/lane-corrected.txt 42 41`. [cases.tsv](checks/cases.tsv) gives the input, old round, new round, expected output and observed status of each run. The [compiled replay](../multi-sed-replay/attempt.md) runs the cases in table order, substitutes the fresh captures for the checks/*.txt paths and verifies stdout, stderr and exit codes.

For each of the three [negative diffs](negative), apply the patch to a fresh copy as described in the replay notes, then use that copy’s directory as the working directory. For omitted and source, the compiler options were `--no-color --check Dispatch.idric`. For shared, the options were `--no-color --cg chez -o shared Dispatch.idric`. Run that last executable with the original packet and rounds 42 and 41. Its last changed reference is wrong. The .cmp files show the one-based byte index followed by the two octal byte values.

## Independent grading

The pinned [Ithon frontend](https://github.com/dilapidated-shed/ithon/tree/74ab6d6044b07b76a910978437a34a6b5ac6acda) ran in its checked host mode. The replay used a temporary copy of ai-ci's evals directory with the original cases, packet hashes, criteria and grader. In the copy, replace just lane-challenged-other-round.txt with checks/forward.txt and lane-corrected.txt with checks/reverse.txt under behavioral-development/packets. Their bytes must match the independent pins in [ai-ci’s packet table](https://github.com/isomorphisms/ai-ci/blob/55841e46537eb99310d11316761b6f685f1eaa62/evals/behavioral-development/packets.tsv).

The grader arguments were `grade.pi grade CASE_ID 0 ANSWER_PATH`. Read the verdict column. The process can exit successfully when grading a wrong answer. For [the eight recorded checks](grading/answers.tsv), use the two dispatch answer files in grading. For each reversed answer, reverse the order of the same three lines. The full replay used the [workflow's check.pi invocation](https://github.com/isomorphisms/ai-ci/blob/55841e46537eb99310d11316761b6f685f1eaa62/.github/workflows/behavioral-development.yml). The two output tables matched the baseline byte for byte.

Replace just lane-challenged-other-round.txt with the output from the shared negative program and grade the Copper control again. The recorded exit was 1 and stdout was empty. The last diagnostic line is in grading/broken-diagnostic.txt. Restore checks/forward.txt to that path and the result is grading/restored.tsv.

## Direct submission to the newer ai-ci consumer

On [ai-ci 787130b](https://github.com/isomorphisms/ai-ci/blob/787130b098b503451f9fb87416b42f734efd843d/evals/behavioral-development/README.md#optional-external-amendment) the producer can submit an external packet without replacing a fixture. Build [Dispatch.idric](Dispatch.idric) and run the 42 to 41 case. Capture stdout as packet.txt in a new directory alongside [variant.tsv](grading/variant.tsv). The declared generator revision is the SHA-256 of the .idric source. The hashes refer to the exact checked-in bytes. Use the pinned Ithon launcher with `dispatch.pi NEW_OUTPUT ITHON dispatch_reference.pi SUBMISSION_DIRECTORY` and absolute paths.

The local run admitted the generated packet. The [observed effects](grading/external-effects.tsv) cover the six inputs selected by ai-ci under two tags and two orders. This uses a reference candidate, with no model trials. Just the other-round packet was supplied by this example. To challenge admission, repeat with the [shared defect](negative/shared.diff) and [its own accurate manifest](grading/rejected-variant.tsv) renamed variant.tsv. The [independent comparison refused it](grading/external-rejection.txt) before candidate evaluation.

## What the evidence supports

All 11 transformation checks and 8 answer checks matched expectations. The compiler rejected attempts to omit an edit under a correct specification and to reuse a witness for a different packet. The intentionally broken shared definition compiled and failed the independent comparison. No fallback was used.

No compiler extension was needed for this grammar. The [Reify sketch](https://github.com/walnut-burgundy/reify/blob/0163a846e4b71d6495deb857447512001ced5197/docs/examples/coupled-substitution.idric#L5) fails to parse at its proposed arrow constructor. A named constructor can express the data. This probe leaves arbitrary bindings, permutations and overlaps, simultaneous swaps, inference of roles and atomic publication untested. It validates only the specified amendment form and trusts the supplied reading. Uniqueness is enforced in the scanning code. The evidence in Change concerns the reconstructed texts. Actual output bytes still need the independent check.
