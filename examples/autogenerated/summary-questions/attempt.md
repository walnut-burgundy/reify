# What did the summary discard?

## Purpose and intended behavior

Take a question that somebody asks after a summary has been made.
Can we answer it from the summary alone? If two source records show why
we cannot, print both. If the original lacks the evidence, say where.

## Type-system sketch

A source row has a stable name and answers to named questions. Each answer
is either observed text or absent. The reader selects old questions and
one further question independently. Source names let us inspect a result.
Only the selected answers form a key.

- `project` takes a row and the old questions to a named key or an error.
- `investigate` takes the source text, the old questions and the new question
  to a finite comparison or a diagnostic.
- Each witness carries two names with the same old key and unequal observed
  answers. Refinement appends the new answer to each old key. Deleting
  the last coordinate must recover that row's original key.

Every old answer must be available. A gap in the new answers prevents a
complete refinement, even when all *observed* answers agree. A gap and a
counterexample can coexist. A misspelled question is an error. Repeated
names, malformed rows and inconsistent historical checks must fail before
the program prints a partition.

Use pure functions for all comparisons. Only the outer action needs
arguments, UTF-8 file input, stdout, stderr and exit status. The target is
Linux x86-64 with Idriç and Chez. Equalities are checked on finite inputs
at runtime. A reader supplies the interpretation of a text.

## Idriç attempt

[Source.idric](Source.idric) computes the Hedy answers directly from
the typed strings. It accepts ASCII and Arabic-Indic decimal digits only.
For comparison with 42, removing leading zeroes after mapping digits to
ASCII implements integer equality here. Historical equality keeps those
zeroes. Exact copying uses the original characters. Mixed means at least
one digit from each range. The code points, converted strings and three
verdicts in the [pinned input](https://github.com/isomorphisms/feminist/blob/9141c9d47e4e55c6fb4ef451e5b1778e68f60b79/programming/answers.tsv)
serve as independent checks. The local copy has SHA-256
`e2b015df2b399501373a332e7dbaafcd5cbaf1189f5c0cfc4b03b5d80ce1a920`.

[Ask.idric](Ask.idric) examines every unordered pair with two observed
answers. The type of `Witness` requires evidence of equal keys and
unequal answers. The source names are for auditing. Counting them as
part of the key would defeat the experiment.

Why does this give the coarsest partition? A summary that answers the
selected questions must separate any two rows that differ on one.
Grouping by the complete list of answers separates just those pairs.
For a new question with complete evidence, absence of a witness lets us
assign the common answer to each old key. Appending the answer to the
old key groups precisely the rows that still agree. This argument is
about the supplied finite table. The program does no text interpretation.

## Replay

Tested on Linux x86-64 with [Idriç e9262d6](https://github.com/isomorphisms/Idric/commit/e9262d6d39fe7ffe3171781d8c34afd52e9a7817)
and Chez 10.4.1. The [compiler package](https://github.com/isomorphisms/Idric/actions/runs/52180319801/artifacts/18003204388)
contained `tm-idric-linux-x86_64.tar.gz` with SHA-256
`6da3daf1d550693cc5363f70e522b1cd5b8d1e6c677a5154628b60980196394e`.

Use absolute paths for B (extracted `tm-bundle`), E (this directory)
and T (a fresh writable directory containing an empty `bin` directory).
For compilation and execution use the following environment.

| Name | Value with the path substituted |
| --- | --- |
| PATH | `B/runtime/bin:/usr/bin:/bin` |
| CHEZ | `B/runtime/bin/scheme` |
| SCHEMEHEAPDIRS | `B/runtime/lib/csv10.4.1/ta6le` |
| LD_LIBRARY_PATH | `B/compiler/app` |
| IDRIS2_PREFIX | `B/compiler` |

Use E as working directory for the compiler. These are the command
records with the same path placeholders as above.

| Step | Invocation |
| --- | --- |
| Build | `B/runtime/bin/scheme --script B/compiler/app/idris2.so --no-color --build-dir T/build --output-dir T/bin --cg chez -o ask Ask.idric` |
| Build the population example | `B/runtime/bin/scheme --script B/compiler/app/idris2.so --no-color --build-dir T/build --output-dir T/bin --cg chez -o scopes Scopes.idric` |
| Build the tests | `B/runtime/bin/scheme --script B/compiler/app/idris2.so --no-color --build-dir T/build --output-dir T/bin --cg chez -o check Check.idric` |
| Run all cases | `T/bin/check E` |
| Ask one question | `T/bin/ask E/answers.tsv mixed arithmetic historical exact` |
| Predict all four verdicts | `T/bin/ask E/answers.tsv after-edit arithmetic historical exact mixed` |
| Print the population plans | `T/bin/scopes` |
| Compare the plans | `T/bin/ask E/scopes.tsv compared represented recipients` |

The other [examples](README.md) give arguments relative to E. A complete
report, a counterexample and an incomplete observation are all valid
research results (exit 0). Invalid requests exit 1 with a diagnostic.

## Results and limits

[Check.idric](Check.idric) passed 31 checks. The CLI reports for
[mixed digits](mixed.expected.tsv), [all four verdicts after editing](edit.expected.tsv)
and [the population plans](scopes.tsv) matched their expected files byte
for byte. The latter file is a hand-written prediction. Keep it separate
from the output of `scopes`.

Two changes in scratch copies locate the limits of the role check.

1. Remove the expected-failure wrapper around `confused` in
   [Scopes.idric](Scopes.idric). Compilation fails because the second
   argument supplies `Population Representation` where `Population Evidence`
   is required. The regular build checks for this particular mismatch.
2. In `represent`, also set `compared := Include (groups claimants)`.
   This constructs a fresh evidence selection, so compilation succeeds.
   The check against `scopes.tsv` fails. In particular, changing
   representation alone must leave both A and B available for comparison.

The suffix test first used `∘` for composition. This compiler reported
an undefined name, so the test spells out the predicate directly.

The [original run](https://github.com/walnut-burgundy/reify/blob/9d2069fe40be4de09c1af0951d211645d11a0be9/examples/autogenerated/summary-questions/attempt.md#results-and-limits)
also tested two variations. Reversing the source rows and permuting the
old questions preserved both conflicting pairs. Removing the Western-digit
condition from `mixed` counted `٤٢` as mixed. The altered program compiled
and the first check failed with exit 1.

There was no fallback. The initial attempt to select gaps by matching
only `Nothing` inside a list comprehension failed coverage checking.
Binding both possibilities and filtering with `isNothing` worked on
the same compiler. No language change was needed. The mixed-gap test
keeps a known disagreement visible alongside one missing answer.

This run checks a bounded reconstruction against the published Hedy
table. It runs neither Hedy’s classroom input path nor a perception
experiment. It does not estimate an economic effect, decide a dispute
or evaluate a model’s ability to choose questions.
