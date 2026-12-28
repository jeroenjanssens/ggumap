# Plan: submit ggumap 0.1.0 to CRAN

Decisions (2026-11-22):

* Benchmarks (bench/, the README "Performance" section, the benchmarks
  article) stay out of this release; they remain uncommitted for now.
* Keep the minimum Rust version at 1.90.
* Keep palmerpenguins (Suggests) for the vignette and README.
* Claude may push to `main`.

Status legend: [x] done, [ ] to do, [~] needs Jeroen.

## Phase 1: Blocking fixes

- [x] 1.1 Commit the pending feature work without the benchmark changes:
      reject geoms that need their own statistic, embed facet-copied rows
      once, `umap_embed()` + regular geom in docs, tests and snapshots.
- [x] 1.2 `MASS` in Suggests. Examples, vignette and visual test that use
      `geom_density_2d_filled()` only run when MASS is installed.
      (Cause of both ERRORs in `R CMD check --as-cran`: with
      `_R_CHECK_SUGGESTS_ONLY_` undeclared packages are unavailable.)
- [x] 1.3 PDF manual WARNING: local only (TeX not on PATH in non-login
      shells; `R CMD Rd2pdf` succeeds with TinyTeX on PATH). Confirm on
      win-builder and in a Debian container (see 4.4), because raylibr
      6.0.5 was rejected on exactly this warning.

## Phase 2: DESCRIPTION, metadata, docs

- [x] 2.1 Quote software names in Description ('Rust').
- [x] 2.2 `Copyright:` field pointing at `inst/AUTHORS` (as raylibr does
      for inst/COPYRIGHTS).
- [x] 2.3 `.Rbuildignore`: `^CRAN-SUBMISSION$`, `^\.claude$`.
- [x] 2.4 Every exported function and S3 method documents its return value.
- [x] 2.5 Spelling (`spelling::spell_check_package()`, add `inst/WORDLIST`).
- [x] 2.6 URLs (`urlchecker::url_check()`), incl. https://ggumap.jeroenjanssens.com/.
- [x] 2.7 Example timings: each Rd < 5 s elapsed, CPU/elapsed < 2.5 under
      `_R_CHECK_LIMIT_CORES_`.
- [x] 2.8 NEWS.md describes 0.1.0 as released (incl. the new geom check).

## Phase 3: Rust

- [x] 3.1 Vendored crates, offline build, `-j 2`, CARGO_HOME in src/ and
      removed afterwards, rustc/cargo versions printed (already in place).
- [x] 3.2 Look up the rustc version on CRAN's check machines and record
      it in cran-comments.md (MSRV 1.90 is kept; `ordered-float` 5.5.1
      needs 1.90, `wide`/`safe_arch` 1.89).
- [x] 3.3 Re-check that installation leaves no `src/.cargo`, `src/vendor`
      or `src/rust/target` behind and never touches the network.
- [x] 3.4 `cargo run --bin document` at install time: now development builds
      only (it broke the win-builder install; see log).

## Phase 4: Checks

- [x] 4.1 Local `R CMD check --as-cran` with `_R_CHECK_LIMIT_CORES_=TRUE`
      and TeX on PATH: 0 errors, 0 warnings, 1 note (new submission).
- [x] 4.2 GitHub Actions green: macOS, Windows, Ubuntu devel/release/oldrel,
      rustc 1.90 offline.
- [x] 4.3 R-hub v2 workflow (`.github/workflows/rhub.yaml`) and runs on:
      linux, macos-arm64, windows, nosuggests, clang-asan, clang-ubsan,
      gcc-asan, valgrind, rchk. All OK except nosuggests (container BLAS
      hangs on any matrix product; not ggumap, see log).
- [x] 4.4 PDF manual in a Debian container (R-devel + TeX Live).
- [x] 4.5 win-builder R-devel and R-release on 57c67e3: 1 NOTE each.
      mac-builder: HTTP 502 three times (optional).
      [~] Results arrive by email at jeroen@jeroenjanssens.com: paste them.

## Phase 5: Submission

- [x] 5.1 cran-comments.md in raylibr's structure: submission, bundled
      code, Rust, examples/tests/threads, test environments with exact
      versions, results.
- [x] 5.2 Submitted (2026-11-25, 0fbba8b) and confirmed by the maintainer.
- [x] 5.3 Answer reviewers. Every resubmission bumps the version
      (0.1.1, ...) and gets a "Resubmission" section; never move tags.
- [x] 5.4 After acceptance: tag v0.1.0 (0fbba8b, the submitted commit),
      GitHub release, development version, CRAN badge in README.

## Log

* 2026-11-22: rustc on CRAN (from gifski's install logs): Debian 1.98.1,
  Fedora 1.99.1, Windows (Rtools) 1.92.0, macOS release 1.93.0, but
  **macOS oldrel (arm64 and x86_64) 1.84.1**. 1.84 is not reachable
  without patching Apple's `nndescent` (needs `wide` 1.x = 1.89 and
  `getrandom` 0.4 = 1.85); only `ordered-float` could be downgraded. MSRV
  stays 1.90: ggumap will not install on the two oldrel macOS flavours.
  Stated in cran-comments.md.
* 2026-11-22: local `R CMD check --as-cran` (clean `git archive` of HEAD,
  `_R_CHECK_LIMIT_CORES_=TRUE`, TinyTeX on PATH): 0 errors, 0 warnings,
  2 notes (new submission; HTML Tidy too old locally, R-hub `vnu` covers
  HTML validation). Examples: stat_umap 1.0 s elapsed. Tests 14 s.
  Install 50 s; offline, `-j 2`, no `.cargo`/`vendor`/`target` left.
* 2026-11-22: the PDF-manual WARNING of the first run was local: `tex`
  was not on PATH in the non-login shell. With TinyTeX on PATH it is OK.
* 2026-11-22: `umap_threads()` also honours `OMP_THREAD_LIMIT` (extra
  safety against the CPU/elapsed NOTE on flavours without
  `_R_CHECK_LIMIT_CORES_`).
* 2026-11-22: Debian container (r-base, R 4.6.2, TeX Live 2026/Debian):
  `R CMD Rd2pdf` exit 0, 100 KB PDF, 40 KB log (only inconsolata italic
  font-substitution warnings). Tarball piped via stdin: Docker Desktop
  does not share /tmp or /private/tmp here.
* 2026-11-22: GitHub Actions all green on eda2c7f (5 R CMD check jobs,
  rustc 1.90 offline, rust, lint, format, coverage, pkgdown).
* 2026-11-22: R-hub run 1 (eda2c7f): OK on linux, windows, macos-arm64,
  m1-san, gcc16, lto, valgrind (status OK). Failures:
  - clang-asan, clang-ubsan, clang23, rchk, vnu: `tar xf vendor.tar.xz`
    needs an `xz` binary, which those containers lack. Fixed in e92984e:
    Makevars unpack with `untar(tar = "internal")`. Verified locally
    with failing `tar`/`xz` stubs first on PATH, and in the Fedora 44
    nosuggests container.
  - gcc-asan, nosuggests (both Fedora 44): hung in `R CMD build`
    ("installing the package ... creating vignettes") until the 6 h
    GitHub limit. Not reproduced locally in the nosuggests image
    (install, embeddings with 1 and 2 threads, a full ggplot build all
    finish in seconds). Rerun with a 90-min timeout.
  - valgrind: no invalid reads/writes or uninitialised values. 165 bytes
    "definitely lost" from extendr's Err -> R error path (longjmp over
    Rust frames) in tests that raise errors on purpose. Not fixable in
    ggumap; leave.
* 2026-11-22: install-time `cargo run --bin document` builds all crates a
  second time in the dev profile: 28 s (vs. 14 s release) on macOS,
  1 min 27 s (vs. 53 s) in the Fedora container. Recommend removing it
  from Makevars (open question 3.4).
* 2026-11-22: win-builder R-devel and R-release uploaded (eda2c7f/cef26da
  package code; results by email). mac-builder upload failed twice with
  HTTP 502 (server side); retry later.
* 2026-11-23: R-hub run 2 (internal untar): rchk, clang-asan,
  clang-ubsan, clang23, vnu now OK. valgrind: same leak-only report
  (status OK). gcc-asan and nosuggests hung again (90-min timeout).
* 2026-11-23: both hangs diagnosed with a temporary debug workflow
  (branch `debug-fedora-hang`, deleted afterwards):
  - gcc-asan: `Rscript -e 'system("rustc --version", intern = TRUE)'`
    hangs in the ASAN build of R when `rustc` is rustup's proxy; calling
    it from bash works. With Fedora's own `rust`/`cargo` (1.100, dnf) the
    whole `R CMD build` incl. vignette takes 3 min. Not a ggumap bug; the
    R-hub workflow now installs Rust with dnf in Fedora containers.
  - nosuggests: the container's BLAS (FlexiBLAS OPENBLAS-OPENMP,
    `OMP_THREAD_LIMIT=2`) hangs on any matrix product, also without
    ggumap loaded: `m %*% m` for a 500x500 matrix and `MASS::kde2d()`
    both time out, also with `OPENBLAS_NUM_THREADS=1`. The vignette's
    `density` chunk is the first to do a matrix product. Not a ggumap
    bug; nosuggests is left out of further runs. (Could be reported to
    r-hub/containers.)
* 2026-11-23: R-hub on final package code: gcc-asan, gcc16, lto OK with
  Fedora's Rust; valgrind OK (same 165-byte extendr leak); linux, windows,
  macos-arm64, m1-san OK. GitHub Actions green on 81b2d1f.
* 2026-11-23: final local `--as-cran` on 81b2d1f: 0 errors, 0 warnings,
  3 notes (new submission; HTML Tidy local; "unable to verify current
  time" = time-server lookup failed). stat_umap examples 0.87 s, tests
  13 s, install 46 s. win-builder re-uploaded with this code.

## Still open

* [~] win-builder emails (R-devel and R-release, for 81b2d1f): paste into
  cran-comments.md, replacing the TODO line.
* [~] mac-builder: retry `devtools::check_mac_release()` when it accepts
  uploads again (optional; R-hub macos-arm64/m1-san and GitHub macOS pass).
* [ ] 3.4 decide on `cargo run --bin document` at install time (doubles
  build time).
* [~] Optional: report the nosuggests BLAS hang to r-hub/containers.
* [~] Submit: `devtools::submit_cran()`, confirm the email.
* 2026-11-24: all benchmarks redone on AC power (Apple M4 Pro, ggumap at
  81b2d1f): full suite 48 min, README suite 13 min, no failed runs.
  Committed in b611141 (tooling) and 1c4b64d (results, article, README
  Performance section). The README's claims still hold. The package
  tarball gains README-benchmark.png (74 KB) and the README section; the
  win-builder uploads predate this but the package code is unchanged.
* 2026-11-24: memory fixes (48e358e): R no longer copies the data (553 ->
  15 MB of R allocations for a 120 MB matrix; scale = TRUE now done in
  Rust). ggumap re-measured in both suites (on battery, as agreed): MNIST
  70k extra memory 2.3 GB -> 0.7-0.8 GB, peak 3.1 GB -> 1.3-1.4 GB (now
  the lowest of all contenders); times and quality unchanged.
* 2026-11-25: win-builder (R-release 4.6.2 and R-devel r90926, uploads of
  81b2d1f): install ERROR in `cargo run --bin document` (debug build
  script "is not a valid Win32 application", os error 193); the release
  build itself succeeded. Fix: the document step only runs with NOT_CRAN
  set. CRAN-style install now 24 s instead of ~50 s. NOTE: possibly
  misspelled Healy, McInnes, UMAP, embeddings (explained in
  cran-comments.md).
* 2026-11-25: win-builder R-release on fb3034f: installs, Status 1 NOTE
  (new submission + spelling). But stat_umap examples took 7.2 s there
  (win-builder ~6.5x slower than local). Examples reduced to 2 UMAP
  computations and 3 plots (umap_embed + geom_bin_2d moved to umap_embed's
  examples): locally 1.43 -> 0.70 s CPU, 1.10 -> 0.60 s elapsed.
* 2026-11-25: new CI job "windows (release, CRAN's Rust 1.92)": GNU host
  toolchain 1.92, plain R CMD build/check without NOT_CRAN (verified in
  its logs). All jobs upload 00install.out. It passes on the pre-fix code
  too (temporary branch, deleted), so win-builder's os error 193 is
  machine-specific; win-builder stays the final check.
* 2026-11-25: win-builder on the final code (57c67e3, uploaded over
  HTTPS because this network blocks FTP): R-release and R-devel both
  Status 1 NOTE (new submission + spelling). stat_umap examples 2.4 s
  and 4.6 s, tests 69 s and 129 s. Ready to submit.
* 2026-11-25: R-hub on the final code (5938bd7; clang22 on 97a98cd): OK on
  linux, windows, macos-arm64, m1-san, gcc16, lto, gcc-asan, clang-asan,
  clang-ubsan, rchk, vnu, valgrind (same 165-byte extendr leak) and
  clang22. clang23 failed twice while installing dependencies (R-hub's
  xfun/processx binaries need ASan symbols), not in ggumap.
* 2026-11-25: submitted 0.1.0 to CRAN from 0fbba8b (all CI green, local
  --as-cran 0 errors/0 warnings). Waiting for the maintainer to click the
  confirmation link in CRAN's email; then CRAN's checks and review.
* 2026-11-25: the maintainer confirmed the submission.
* 2026-11-25: CRAN pre-tests passed, pending manual inspection. Debian
  (r-devel gcc, rustc 1.98.1) and Windows (r-devel): Status 1 NOTE each
  (new submission + the 4 explained words). Debian: install 47 s,
  examples 4 s, tests 26 s, vignette 7 s, PDF manual OK.
* 2026-11-25: R CMD check and test coverage no longer run for commits
  that only change files outside the package (paths-ignore, ccf5844),
  after three red runs caused by GitHub not providing a macOS runner.
* 2026-12-28: ggumap 0.1.0 is on CRAN. First check results: OK on all four
  macOS flavours, including both oldrel ones (rustc on oldrel arm64 is now
  1.91.1, so the "Minimum Rust version" caveat in cran-comments.md is
  outdated); Fedora clang and gcc: 1 NOTE, "Please ensure forceSymbols =
  TRUE in 'ggumap.so'". Windows and Debian: no results yet.
* 2026-12-28: fixed that NOTE in the development version with
  `R_forceSymbols()` in src/entrypoint.c. Local `--as-cran` without the
  PDF manual (R 4.6.2): 0 errors, 0 warnings, 1 note (development version
  number). Not yet confirmed on Fedora.
* 2026-12-28: test-interrupt.R failed once ("finished 2") while an R CMD
  check ran alongside it, then passed 4 of 4 times on its own, as it did
  with 0.1.0. It interrupts after a fixed 6 seconds, so it depends on timing.
* 2026-12-28: "windows-latest (release)" fails on main and on v0.1.0 since
  Rust 1.101 (stable since 2026-12-24): every call into Rust segfaults.
  Rust 1.101 uses native thread-local storage on *-windows-gnu
  (rust-lang/rust#159021), which needs binutils >= 2.44; Rtools45 has
  2.43.1. Reproduced without R, extendr or ggumap: same GCC and runtime,
  ld 2.43.1 crashes, ld 2.47 works.
* 2026-12-28: fix: link with `-Wl,--disable-dynamicbase` on Windows when
  rustc >= 1.101 (tools/config.R). Full check OK with 1.101, MSVC and GNU
  hosts (unconditional flag, temporary branch, deleted). Remaining risk
  (untested): Windows can still move the DLL if its address is taken.
* 2026-12-28: CRAN: r-devel and r-oldrel Windows OK, with binaries.
* [ ] Release 0.1.1 (forceSymbols, Rust 1.101 on Windows) in a month or two;
  sooner if CRAN's Windows machines move to Rust >= 1.101.
* [ ] Report the linker problem to Rtools and extendr.
* [ ] Remove the flag when Rtools ships binutils >= 2.44.
