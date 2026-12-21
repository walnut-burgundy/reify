# Did the bad program reach the type check?

Cross the Venn host consumer and a copy that passes an Integer to putStrLn with an installed or empty compiler prefix. Each main function claims IO (). With the libraries present, require successful compilation of the original and a type mismatch in the modified source. With the libraries missing, both cases should stop before checking the argument. Use a fresh source and build directory for each case and confirm a failed compile leaves no executable.

## Observations

The original ran and printed venn-consumer-ready. The wrong argument failed with an Integer and String mismatch. Both empty-prefix builds failed to find Prelude. These three failures all returned 1 and left no executable. No fallback was needed.
