# Older versions

These sources are superseded. Each one is an earlier or alternative version
of functions whose current source is elsewhere under `src/` (the file named
in the `source` column of `data/functions.tsv`). No build uses them:
`scripts/verify.py` skips this folder and the port compiles only the files
`data/functions.tsv` names.

They are kept for reference, for example to see which matching method first
produced a function. Read the current version instead when studying the code.

The folders keep the layout `src/` had before it was grouped by game area
(one folder per matching method): `src/_older/sweep/usa/x.c` was
`src/sweep/usa/x.c`.
