# What may a summary forget?

Start with [a programming lesson](#which-answers-count-as-42) or
[a design question suggested by reading Kimberlé Crenshaw](#who-stays-in-the-comparison).
In both experiments, try to find two inputs that agree on everything
you saved and disagree on something you want to know.

## Which answers count as 42?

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

### Can we update all four answers without the original string?

Try `answers.tsv after-edit arithmetic historical exact mixed`. Each
four-bit result answers the same four questions **after** converting the first
digit. The edit can produce a string outside our original list. We mark
that string directly.

| Same old code | Originals | After converting the first digit | New codes |
| --- | --- | --- | --- |
| 1101 | `4٢`, `٤2` | `4٢`, `42` | 1101, 1110 |
| 1000 | `042`, `٠٤٢` | `042`, `0٤٢` | 1000, 1001 |
| 0000 | `43`, `٤٣` | `43`, `4٣` | 0000, 0001 |

In the last two rows the exact-copy verdict stays false either way.
Only the mixed-digit question exposes the difference. There are six
distinct edited codes. Keeping **both** the old and edited codes requires
[eight classes](edit.expected.tsv). On this sample every input now
stands alone.

Change `after-edit` to `after-all` to convert every digit. Now the old
code suffices. From `(arithmetic, historical, exact, mixed)` we get
`(arithmetic, historical, historical, 0)`. The historical comparison
already converted all digits before checking for an exact match.

In a copy of the TSV, append a column named `final-western` and enter
`1 0 0 1 1 0 1 0` down it, one value per row. Ask that question in
place of `after-edit-exact`. It also separates the mixed pair. Which
two other pairs does it separate? [Check the prediction](Check.idric).

Keeping that extra bit with the old four answers lets us predict the
four edited verdicts on the eight rows. Try two more strings, `0٤2` and `٠42`.
Both have a leading zero, mix digits and end in Western `2`. Converting
the first digit leaves the first string mixed and turns the second
into `042`. This proposed repair fails on the enlarged sample.

### A bit that works for any length

Ask whether **any Arabic-Indic digit occurs after the first position**.
Try `answers.tsv after-edit arithmetic historical arabic-tail`.

The first digit will be Western. The answer to our new question is
therefore exactly the mixed-digit verdict after the edit. Arithmetic
and historical equality stay fixed. Exact copying succeeds precisely
when historical equality holds and no Arabic-Indic digit remains.
This reasoning covers every nonempty string over the two supported
digit sets. [The check](Check.idric) exercises the ten examples.

Thus one extra bit suffices alongside the old verdicts. Zero extra bits
fail on `43` and `٤٣`. For predicting just the edited verdicts we can
even drop the old exact-copy and mixed-digit bits.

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
when the plaintiffs can use it for their claim. The separate
`plaintiff-scope` column codes this reading. Only *DeGraffenreid*
changes. Substitute that column for `wider-evidence` in both runs.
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

## Who stays in the comparison?

In [Crenshaw’s account of *Travenol*, pp. 147–48](https://ideas.wharton.upenn.edu/wp-content/uploads/2018/07/Crenshaw-1989.pdf#page=10),
the plaintiffs could use statistics about a wider pattern of discrimination.
They could not represent Black men, who were also excluded from relief.
Her argument suggests a test for a program that uses one population for
all three purposes. **Can we narrow representation and relief while
leaving the comparison alone?**

[Scopes.idric](Scopes.idric) tries two designs on invented groups A and B.
The [four plans](scopes.tsv) below are possible program states. The
second and fourth rows implement rival responses to the same request.

| Plan | Represented | Compared | Receive relief |
| --- | --- | --- | --- |
| Original | A+B | A+B | A+B |
| One shared selection | A | A | A |
| Change representation first | A | A+B | A+B |
| Then change relief separately | A | A+B | A |

Try `scopes.tsv compared represented recipients`. A record of who was
represented and who received relief makes the two responses look identical.
Only the shared selection loses B from the comparison. Now try
`scopes.tsv recipients represented compared` to detect the last change.

Three ordinary lists can express all four plans. Idriç adds a check at
the point of use. A value marked for representation cannot silently fill
the evidence argument. The compiler must reject that substitution in
`confused`. The same groups may still be chosen explicitly for both roles.
Deliberately putting the wrong groups into a correctly typed selection
passes the compiler. [The independent table check](Check.idric) catches
one such mistake.

### Where did the philosophy enter?

Crenshaw supplied a reason to try to break the shared selection. The
three roles are our proposed interpretation. A reader can dispute the
interpretation even if every check passes. The experiment leaves open
whether a library of these types suffices for other disputes.

Hedy serves a different purpose here. [Its Dutch grammar](https://github.com/hedyorg/hedy/blob/369f65f97dd8f44095c5ef82ecb5bb80c61ae331/grammars-Total/level8.nl-Total.lark#L119-L120)
accepts `herhaal` and `repeat` for [one operation](https://github.com/hedyorg/hedy/blob/369f65f97dd8f44095c5ef82ecb5bb80c61ae331/grammars-Total/level8.nl-Total.lark#L65).
That is a useful [idea to try in Idriç](https://github.com/isomorphisms/Idric/issues/171).
In [§2.1 of their essay](https://vetss.org.uk/wp-content/uploads/sites/165/2025/04/A-case-for-feminism.pdf#page=4),
Felienne Hermans and Ari Schlesinger use the digit rule to ask how the
designer’s experience shapes what seems obvious. Hermans also
[describes how the response to multilingual Hedy helped prompt the essay](https://vetss.org.uk/wp-content/uploads/sites/165/2025/04/A-case-for-feminism.pdf#page=12).
That account leaves the philosophical origins of the keyword rule open.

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
