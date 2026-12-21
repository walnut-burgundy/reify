# Which of the six edits happened?

Inputs are the two external declarations and four assembly calls in the pinned source pair. Each name can be kept or exchanged. This exercise enumerates explicitly supplied bindings, independent of any textual matching algorithm. A declared and a called Symbol have the same two values. A Case names each of the six positions. The pure classifier maps a Case to a predicted duplicate, first mismatched call or preserved arithmetic. A separate classification of the edits says whether a requested full exchange took place.

Generate one TSV row per assignment of the six names. Use exact comparison of the selected callee with the public name of the intended operation. This predicts the first divergent check because the two operations have unequal results on each of the four test inputs. The original and simultaneous swap both preserve the arithmetic. A partial swap leaving only line 122 behind must predict the fraction check. All nonparticipating source, operands, checks, naming conventions and backend behavior are assumed fixed. Only main writes output. This small model has no dependency on the ARM driver or on device I/O.

The program is an Idriç host calculation of expected outcomes. Evidence about compilation, linking and machine behavior of the six-site variants must be collected separately.

## Result

The pinned host compilation and run described in the archive README generated predicted.tsv. All 64 masks were unique. There are 32 predicted duplicate exports, 16 first differences at exit 2, eight at exit 3, four at exit 15, two at exit 16 and two arithmetic successes. Only the all-ones mask describes the requested full exchange. The static HTML interface reads this table. Its six switches and three presets were checked using isolated JavaScript and simulated DOM controls. No new language feature or alternate implementation was needed.
