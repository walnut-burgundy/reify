# Follow the mark through one change

## Purpose and intended behaviour

In a long coupling two pins can both move a millimetre and leave their separation unchanged. Change the hand at one end. Which fields of the old record can we still use? The same question arises at a ribbon splice, at a roller, between two weighing frames and on a planter drive. This example takes the [coupled substitution](../../../docs/examples/coupled-substitution.idric) from words to observations.

## Type sketch

- A State describes either a threaded pair with signed turns, a local ribbon mark at a station, a roll at a rightward tangent, a material patch, or a chain with two sprockets. Leads, areas and counts are positive. Mass may be zero.
- `Rule request before after` relates the two semantic records. Each constructor fixes the operation and shares every preserved quantity between both sides. A change of hand applies to both the rod and its socket. Moving to the next seam encounter acts on both the lane and the face.
- `change : (request, source : Text) → Either Text (Change request source)`. The result needs a Rule and two equality witnesses, one tying the complete input to the original state and one tying the output to the new state. Signed displacement and tooth counts are different quantities. Compute density as a ratio of integers.
- Parse and transform without effects. Only the command-line boundary reads a file or writes to stdout. An invalid command, inconsistent report or incomplete input must fail with no output row.
- Check the centre lane and two successive face changes on the ribbon and challenge the other rules with stale, independently calculated fields. Match each record from the start through its final LF.

## Runtime

Use the Idriç host compiler and Chez on Linux x86-64. The example needs decimal text, exact integers, natural number operations, argument and file access. It needs no machine I/O or floating point.

## From one record to another

[Mechanics.idric](Mechanics.idric) takes an operation followed by a file containing one UTF-8 TSV row. It emits one complete replacement row on stdout. The file stays untouched. Integers use canonical decimal spelling, including ASCII minus for negative values. A final LF is required. The independent columns follow the tag in the order below. Derived columns are mandatory on input as well.

| Tag and operation | Independent columns | Derived columns |
| --- | --- | --- |
| [screw](rows/equal.tsv) · `mirror-right` or `reverse-turn` | left rod hand, lead in µm/rev, right rod hand, lead in µm/rev, signed integral turns | left and right tap hands, left and right travel relative to sleeve in µm, right minus left in µm |
| [ribbon](rows/upper.tsv) · `lap` | seam, signed offset in mm, local face at print station | none |
| [roll](rows/below.tsv) · `other-contact` | roller location | contacting face, spin seen in side view |
| [patch](rows/base.tsv) · `area=12` for example | mass in mg, area in cm² | mean mg/cm² as mass/area |
| [drive](rows/planter.tsv) · `swap` | driver teeth, driven teeth, chain pitches | driven/driver turn ratio, distinct links per marked driver tooth, same for driven tooth, first joint return in pitches |

The fractions retain both counts. In the drive record the numerator is the number of **driver teeth**, because a turn of the driver advances that many pitches. No intermediate rounding enters the report.

### Compare the edits

1. Apply `mirror-right` to [equal](rows/equal.tsv). A positive turn moves a restrained RH rod to the right. The right rod **and** its mating tap become LH. The travel there becomes −1000 µm and the gap change becomes −2000 µm. Compare [opposed](rows/opposed.tsv). `reverse-turn` on that result opens the gap with the hands unchanged. A rigid end-for-end rotation of a loose screw requires no change of hand. [Velmex left/right stage](https://velmex.com/product/bislide-left-right-screw-motion) · [Same-hand differential adjuster, Fig. 2](https://proceedings.jacow.org/IPAC10/papers/wepd026.pdf#page=2).
2. Apply `lap` to [upper](rows/upper.tsv) and again to its output. A half twist takes +4 front to −4 back and home. At [zero](rows/centre.tsv) only the face reveals the change. The width must accommodate the mark. [Printer ribbon, Fig. 1 and Figs. 3a–b](https://patents.google.com/patent/EP0017961A1/en).
3. Apply `other-contact` to [below](rows/below.tsv). Keep the belt moving right with its marked side on top. A no-slip roller underneath turns clockwise. One above turns counterclockwise against the mark. The report has no input for skew, load or friction and makes no tracking prediction. [Gates, printed p. 67](https://www.gates.com/content/dam/documents-library/catalogs/light-power-and-precision-manual.pdf#page=69).
4. Apply `area=12` to [base](rows/base.tsv). Spreading 100 mg over 12 cm² changes the mean density while keeping 100 mg. [Coated](rows/coated.tsv) is a separate observation with 20 mg added. No area edit can add that mass. [ELTIM same-spot measurements](https://www.erhardt-leimer.com/global/en/products/measuring-technology/eltim-basis-weight-measurement-systems.html).
5. Apply `swap` to [planter](rows/planter.tsv). A marked tooth meets N/gcd(N,Z) different links on an N-pitch chain with Z teeth. The two orbit sizes exchange, 104 and 26. The least common multiple of 17, 28 and 104 stays 12,376. [Great Plains chart, p. 8](https://cdn-assets.greatplainsmfg.com/manuals/pdf/401-832b.pdf#page=11) · [Parts manual, pp. 46–48, item 81](https://parts.titanmachinery.ua/files/great-plains/%D0%A1%D0%B5%D1%8F%D0%BB%D0%BA%D0%B0%20YP1630F.pdf#page=46). This ideal count assumes continuous engagement of the same chain. Sprocket fit and actual planting accuracy require separate evidence.

See the [worked arguments and diagrams](https://github.com/isomorphisms/exemplia-gratia/tree/industrial-mechanics/industrial).

## Host verification

Source SHA-256 `acee335615271225f3aafac33c910fae16d975b950fc62149263df337fe908b3`. The [Idriç revision](https://github.com/isomorphisms/Idric/tree/2bce7677f513d711875e978bd6f5ad28b9e54d58) identified itself as 0.8.0-2bce7677f. Chez 10.4.1 on Linux x86-64. No fallback.

Use E for the absolute bootstrapped checkout and T for a fresh output directory with a bin subdirectory. The working directory is the one containing Mechanics.idric. PATH began with E/_/.tools/bin, CHEZ pointed to its scheme, IDRIS2_PREFIX to E/_/bootstrap-build, and IDRIS2_PATH to the build/ttc directories in E/_/libs for prelude, base, linear, network, contrib and test in that order.

- `"$E/idris2" --no-color --build-dir "$T/build" --output-dir "$T/bin" --cg chez -o mechanics Mechanics.idric` built the executable.
- `"$E/_/edric" --emit-one-step Mechanics.idric -o "$T/mechanics.one-step"` reported core typecheck PASS.
- For each row of [checks.tsv](checks.tsv) after its header run `"$T/bin/mechanics" "$operation" "rows/$input.tsv"`. All 21 success cases exited 0 with empty stderr and matched the named expected file byte for byte. Applying the inverse from the table to each actual output recovered the original bytes. All 14 REFUSE cases exited 1 with empty stdout and a diagnostic on stderr.
- To challenge the type checker, append **one** declaration below to a fresh copy of Mechanics.idric each time. `"$E/idris2" --no-color --check Mechanics.idric` exited 1 on each designated right-hand side. In order, the contradictions concern hand, face, mass and driver teeth.

```idric
keep_tap_hand : Rule "mirror-right" (Coupling RH (Count 1000) RH (Count 1000) 1) (Coupling RH (Count 1000) RH (Count 1000) 1)
keep_tap_hand = MirrorRight

keep_front : Rule "lap" (Ribbon HalfTwist 4 Front) (Ribbon HalfTwist (negate 4) Front)
keep_front = TurnOver

lose_mass : Rule "area=12" (Patch 100 (Count 10)) (Patch 99 (Count 12))
lose_mass = Conserve (Count 12)

move_one : Rule "swap" (Drive (Count 17) (Count 28) (Count 104)) (Drive (Count 28) (Count 28) (Count 104))
move_one = Exchange
```

### What the checks cover

The type ties the edit to its input and output. The schema recomputes dependent fields, so a stale report cannot enter the transformation. The equality proof alone could certify a wrong renderer. The expected rows check numerical and text consequences independently. An internally consistent false measurement, such as a ribbon mark wrongly entered as front, cannot be detected from that row alone.

### Idriç observations

The first check failed on the Unicode minus operator at this revision. The expression uses addition of the negated left travel. A small frontend test would require `(the Integer 3) − 5` to agree with `negate 2`. The decimal reader also needed an explicit Number result. The host library marks lcm partial. Here Euclid keeps a positive divisor through recursion and uses divNatNZ for exact counts. The compiler checked coverage. The termination argument is the strictly decreasing positive remainder. No claim of a machine-checked termination proof or a general proof of the gearing model is made.
