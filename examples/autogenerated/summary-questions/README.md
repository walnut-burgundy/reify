# What may a summary forget?

A learner types `٤٢`. Another types `4٢`. Both strings represent 42.
Both pass [Hedy’s July 2022 comparison](https://github.com/isomorphisms/feminist/blob/9141c9d47e4e55c6fb4ef451e5b1778e68f60b79/programming/forty-two.md#how-the-answer-got-marked).
Neither copies `42` exactly. If we kept those three verdicts we would
have the same record twice.

[The later discussion about switching keyboards](https://github.com/hedyorg/hedy/issues/4671#issuecomment-1787463780)
suggests another question. Did the answer contain both kinds of digits?
Give the [compiled program](attempt.md#replay) the arguments
`answers.tsv mixed arithmetic historical exact`. The question comes first
after the file. Everything after the question says what we kept.

| Old key, in the order given | Members | Mixed = 0 | Mixed = 1 |
| --- | --- | --- | --- |
| 1 1 1 | `42` | `42` | |
| 1 1 0 | `٤٢`, `4٢`, `٤2` | `٤٢` | `4٢`, `٤2` |
| 1 0 0 | `042`, `٠٤٢` | `042`, `٠٤٢` | |
| 0 0 0 | `43`, `٤٣` | `43`, `٤٣` | |

[The report](mixed.expected.tsv) names both pairs that disagree in the
second row. The fifth class comes from rereading [the strings](answers.tsv).
Erase the names of the members and keep only the three bits. No function
can take `1 1 0` to both 0 and 1.

## Try changing the question

Use the same file with these arguments after its name.

| Ask, then list the retained questions | What to look for |
| --- | --- |
| `historical arithmetic` | `42` and `042` agree on the integer. The comparison keeps the leading zero. Eight unordered pairs disagree. |
| `mixed typed` | Keeping the original strings suffices. |
| `intent typed` | Even the original strings have no record of a deliberate keyboard switch. |
| `after-edit-exact arithmetic historical exact mixed` | Convert only the first digit to Western form, then compare with `42`. The two mixed answers separate. |

That last edit is defined on every row. `4٢` stays `4٢` while `٤2` becomes
`42`. Even the five classes fail to determine the exact-copy verdict after
this edit. A sixth class suffices for this further question on these rows.

In a copy of the TSV, append a column named `final-western` and enter
`1 0 0 1 1 0 1 0` down it, one value per row. Ask that question in
place of `after-edit-exact`. It also separates the mixed pair. Which
two other pairs does it separate? [Check the prediction](Check.idric).

## Two summaries with two classes apiece

Read [the three short accounts of Crenshaw’s argument](https://github.com/isomorphisms/feminist/blob/9141c9d47e4e55c6fb4ef451e5b1778e68f60b79/programming/dispatch.md#why-the-criticism-seems-inconsistent)
and [the cited discussion, pp. 141–49](https://ideas.wharton.upenn.edu/wp-content/uploads/2018/07/Crenshaw-1989.pdf#page=11).
Crenshaw considers how treating Black women as similar to other women
can obscure an injury and how insisting on their difference can cut off
a useful comparison. Here are two questions a reader might bring to
those passages. [The labels](comparisons.tsv) are open to revision.

| Passage | Does a wider comparison enter the decision, whoever uses it? | What use can the plaintiffs make of the comparison as described? |
| --- | --- | --- |
| *DeGraffenreid* | In scope | Obstacle. Hiring white women counted against the claim. |
| *Moore* | Out of scope | Obstacle. The broader comparison was foreclosed. |
| *Travenol* | In scope | Available. The plaintiffs could use a wider pattern of discrimination. |

Try `comparisons.tsv comparison-for-claim wider-evidence`. The first
and third passages go together until the reader asks who can use the
comparison. Reverse the two arguments after the filename. Now the
first and second passages go together until the reader asks how the
obstacle arose. **Neither two-class summary determines the other.**

One objection worth trying is that evidence counts as in scope only
when the plaintiffs can use it for their claim. On that reading, change
the first `in-scope` to `out-of-scope` in a copy and repeat both runs.
Both witnesses disappear. The program can check the consequence of
this reading. Deciding whether it conceals the use made of white women’s
employment takes us back to the passage.

*Travenol* also separates using broader evidence from extending relief
to Black men. One case can challenge the assertion that those answers
are identical. To refute recovery by **any** function we would need a
pair with the same input and different answers. Ask
`comparisons.tsv black-men-excluded-from-relief wider-evidence`.
The two question marks mean those excerpts supply no answer. Nothing
follows about the complete case records.

## Other comparisons

- [Who got the money?](https://github.com/isomorphisms/feminist/blob/9141c9d47e4e55c6fb4ef451e5b1778e68f60b79/programming/household.md)
  asks what a simpler model can prevent us from testing. In the essay’s
  invented rows, `receipts.tsv first total` gives £70 and £60 for the
  same £110. A deterministic function of total alone must agree on these
  two rows. Try `receipts.tsv clothing first second`. Keeping both incomes
  still supplies no clothing expenditures. The example cannot adjudicate
  income pooling.
- [Reify’s two rejected plans](../../../docs/examples/multi-sed.md) supply
  the same test of an edit. `edits.tsv after-restoring-target first-verdict`
  compares the [recorded refusals](../grease-roles/checks/consumer.tsv)
  with the [two Swap.idric outcomes](../grease-roles/checks/after-repair.tsv)
  after restoring one phone name. This reuses those observations.
- For [Albers’s proposed pair of patches](https://github.com/walnut-burgundy/albers/blob/138407fdf5ed26563390cc363046468d728865f7/two-pixels-side-by-side/README.md),
  `patches.tsv right left` holds the original swatch fixed and changes the
  neighbor from black to white. Try `patches.tsv perceived-left left right`.
  There are no observer reports here.

## Supplying a reading

Make a UTF-8 TSV like [comparisons.tsv](comparisons.tsv). Start the
header with `record`, then give each question a distinct name. A record
name should lead back to the passage. Put one answer in each cell.
Use `?` for evidence absent from this source. Choose a question and
the columns of the proposed summary independently. Supplying no retained
columns puts every record together.

[Ask.idric](Ask.idric) lists the old keys and their members. Each
`discarded` line gives the shared key followed by two name–answer pairs.
`preserved` means all answers are known and constant within each class.
An `unobserved` line names the gaps. Known disagreements still count,
but the program withholds the complete partition when any answer is missing.

This is the finite test proposed for [Auto Summarize](https://github.com/isomorphisms/feminist/blob/9141c9d47e4e55c6fb4ef451e5b1778e68f60b79/programming/analogy.md#an-experiment-for-auto-summarize).
The reader supplies the cases, questions and an interpretation that
could fail. No model selects passages or infers what should matter.
