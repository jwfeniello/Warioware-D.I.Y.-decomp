# Data tables

- `functions.tsv`: every function of both regions with its address, size,
  name, and the source file that implements it.
- `matches/*_matches.tsv`: which compiled function replaces which retail
  function. `scripts/verify.py` reads all of them; each matching tool writes
  its own table.
- `differential_usa.tsv`, `differential_exceptions_usa.tsv`: functions that
  behave like retail but don't compile to the same bytes, with their test
  results.
- `sdk_sources.json`, `gamespy_sources.json`, `transfer_sources.json`:
  functions matched against library sources.
