# WarioWare: D.I.Y. decompilation handoff

## Where work stopped

Every detected USA (UORE) ARM9 function now has either byte-matched source or behavior-tested source.

| Coverage | Original function bytes | Functions |
| --- | ---: | ---: |
| Byte-matched | 1,811,838 (82.64%) | 10,007 |
| Fuzzy-only | 380,572 (17.36%) | 300 |
| Combined | 2,192,410 (100.00%) | 10,307 |

The denominator is 2,192,410 original function bytes. These percentages measure code size, not gameplay features. The Europe build and the ARM7 binary are outside this count.

What each category means:

- **Byte-matched** sources compile to the retail bytes. `scripts/verify.py` splices them into the original ROM and checks the SHA-256.
  - 120 of them are assembly, listed in `data/matches/asm_usa_matches.tsv`. They are NitroSDK routines that are `asm` in the SDK sources, the CodeWarrior floating-point and exception runtime, and a linker veneer.
  - Five more are compiler-emitted fragments: four epilogue tails and one exception landing pad that the symbol list splits off as separate entries. They are transcribed and labeled as not real functions.
  - Fuzzy sources later tuned to identical bytes are the `*_exact_*` sources, listed in `data/matches/exact_usa_matches.tsv`.
- **Fuzzy-only** sources are C or C++ that behaves like retail but compiles differently. They are not used in the ROM build, and several compile larger than their retail slot. `differential_usa.tsv` records each one's case count, retail code coverage and comparison strength.
  - One function, `main 0x020B5A2C`, is accepted below the 0.6 coverage gate. Most of it is a catch landing pad that only exception unwinding reaches; the reason is recorded in `differential_exceptions_usa.tsv`.

## Start here on the existing Windows machine

Run from `D:\warioware-diy-decomp` in PowerShell with `$python = 'C:\Users\jwfen\miniconda3\python.exe'`.

```powershell
& $python scripts/count_usa_coverage.py
& $python scripts/verify.py
& $python scripts/check_differential.py --workers 3
```

`check_differential.py` re-runs the generic comparison for every fuzzy source and takes about two hours with three workers. Keep background jobs under about 8–9 GB of memory: an earlier run with many parallel emulators crashed the machine.

## How the fuzzy evidence works

`scripts/differential.py` runs retail and rebuilt code in Unicorn on seeded random states.

- **Memory:** both copies get the module images. Other memory is filled lazily with the same seeded data.
- **Calls:** every call out of the function goes to a recording stub. Arguments are compared only for registers the real callee reads, found by running each callee's retail code (cached in `build/callee_inputs_usa.json`). Stubs fill stack buffers passed to them identically on both sides, and stack data passed by pointer is compared too.
- **Pass condition:** a case passes when calls, arguments, memory written outside the frame, saved registers and the return value all agree.
- **Timeouts:** cases that hit the step limit are retried with a higher limit before they are judged.
- **Setups:** a per-function setup file (`setups/<name>.py` beside the source) can shape inputs and callee results, or raise the step limit, to reach guarded code. Setups must not weaken the comparison.

Limits worth knowing:

- **Per-function only:** each function is tested on its own. A full game frame, full-game playback and a playthrough remain untested.
- **Unchecked paths:** coverage shows what each function's cases reached. Some branches are unreached, for example paths that need a callee to write specific stub data.
- **Weaker strength:** several functions passed only at reduced stack-snapshot strength, recorded as `fill` and `snapshot` in the manifest.
- **Uninitialized values:** a few match retail behavior that reads uninitialized values, or depend on matching retail's stack layout. Their sources say so in comments.
- **Indirect calls:** for calls through function pointers or vtables, the callee is unknown, so only `r0` is compared. A wrong later argument to an indirect call can pass undetected; one such error (the draw callback in `main 0x02017370`) was found during byte matching and fixed.
- **Leftover registers:** many sources pass a value retail leaves in a register from earlier code, written as an explicit argument. The comparison treated that register as a callee input. Later checks show some of these registers are not real inputs, so those arguments are harmless but artificial.

## How to continue

- **Byte matching.**
  - `build/near_matches_usa.tsv` ranks fuzzy sources by how many instruction words differ from retail (`scripts/rank_near_matches.py` rebuilds it).
  - `scripts/diff_exact.py <source>` shows the differences; `scripts/promote_exact.py <source>` moves an identical one into the byte-matched set; then run `verify.py` and `index_matches.py`.
  - `build/matching/BRIEF.md` lists tricks that worked.
  - Most remaining near misses differ only in register allocation, which `tools/decomp-permuter` is designed to search.
- **Readability.** Most hand-written fuzzy sources are named `Function` and use raw offsets. Naming functions and introducing struct types is the next step that makes the code useful.
- **Gameplay confidence.** The earlier suggestion still applies: run a full microgame frame from `AdvanceMicrogameSimulation` (ITCM `0x01FFB108`) on retail and rebuilt code and compare per-object state after each frame.
- **Europe.** Most code is shared, so many USA sources should transfer to the Europe build.

Working files under `build/` (`handwork`, `matching`, `asm_transcriptions`) are exploratory and may be absent in a fresh clone. The promoted sources under `src/` and the manifests under `data/` are the durable record.
