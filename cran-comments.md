## Resubmission

This is a resubmission of the package update from v0.3.0 to v0.3.1 (a regular
version update; not a resubmission of a previously rejected package).

Changes since v0.3.0, responding to reports of load-time undefined-symbol
failures on Ubuntu 22.04 (tractoverse/riot#27) and a link-time warning on
CRAN's `r-release-macos-x86_64` flavor:

* **`NeedsCompilation` is now `yes`.** Previously `no`, the package depended
  on CPU-family-specific pre-built VTK static libraries downloaded at install
  time; Debian/r2u treat "no compilation" as "build once", so arm64 received
  the amd64-built package and riot failed at install time. The package now
  ships a minimal C source file with `R_init_rvtk` registration, forcing
  per-architecture builds so the correct archive is selected at install time.
* **The pre-built linux-aarch64 archive is rebuilt on an Ubuntu 22.04
  baseline** (GCC 11 / glibc 2.35) instead of 24.04 (GCC 13 / glibc 2.39),
  fixing the `_ZSt15__try_use_facetISt11__timepunctIcEEPKT_RKSt6locale`
  undefined-symbol load failure on Ubuntu 22.04. The rebuilt archive is
  republished on the v9.7.2 GitHub release.
* **The pre-built linux-x86_64 archive is likewise rebuilt on Ubuntu 22.04**
  (GCC 11 / glibc 2.35) instead of `ubuntu-latest` (GCC 13 / glibc 2.39).
  The x86_64 twin of the same defect caused the same
  `__try_use_facet`-style load failure on Ubuntu 22.04 (the platform CRAN
  checks report against). The rebuilt archive is republished on the v9.7.2
  GitHub release.
* **The pre-built macOS x86_64 archive is rebuilt with
  `-DCMAKE_OSX_DEPLOYMENT_TARGET=11.0`** instead of 13.0, so it links into
  packages built for macOS 11 (CRAN's `r-release-macos-x86_64` flavor, which
  builds R with a 11.0 deployment target). The arm64 archive stays at 13.0.
* **The `prebuilt-audit` workflow gained an `arm64-ubuntu2204` leg** that
  builds R from source in an `ubuntu:22.04` container, installs the source
  tarball, asserts the aarch64 archive is selected, runs the test suite, and
  links several VTK readers.

CI on the fix branches (PRs #33 and #34) is green: `R-CMD-check`,
`riot-check`, `downstream-check`, and `prebuilt-audit` all pass, and the
rebuilt archives are exercised end to end by the same CI that runs on every
push to `main`.

## Update

This is a submission of the package update from v0.2.0 to v0.3.0 (a regular
version update; not a resubmission of a previously rejected package).

## Summary of the update

* **Module availability is now explicit.** `available_modules()` reports the
  exact VTK module set of the detected installation (system or pre-built;
  every pre-built archive ships a `vtk_modules.txt`). `LdFlags()`,
  `LdFlagsFile()`, and `use_rvtk()` validate requested modules by default:
  linking against an installation that lacks a module fails fast at install
  time with an actionable error, rather than at load or link time.
* **Pre-built archives now contain every VTK module buildable without
  external dependencies** (160 static libraries), replacing the hand-curated
  18-module bundle of 0.2.0. Downstream packages link all modules by default
  and can opt in to a subset (`modules = ...`) to reduce link time and
  storage.
* **New pre-built `linux-x86_64` variant compiled with clang + libc++**,
  selected automatically by `configure` when the package compiler targets
  libc++ (e.g. CRAN's `r-devel-linux-x86_64-fedora-clang` flavor). This fixes
  a load-time ABI failure (`__try_use_facet`, `__cxa_call_terminate`) when
  linking the GCC/libstdc++-built archive against libc++.
* **Third-party license notices bundled in the archives were audited and
  corrected** to match exactly what the archives ship.
* **The four issues raised by the 0.2.0 rhub runs** (downstream undefined
  symbols, libstdc++ ABI incompatibility for clang/libc++ consumers, macOS
  deployment target, Valgrind "definitely lost" reports) are addressed and
  documented in the README and vignettes.

## Check results

Local `R CMD check --as-cran --no-manual` on the submission tarball
(R 4.6.2, macOS arm64): 0 errors | 0 warnings | 1 NOTE (pandoc not
installed locally; CRAN's check machines ship pandoc, so this note does not
apply there).

* `R CMD check` passes on the full CI matrix (macOS arm64/x86_64, Windows,
  Linux release/oldrel/devel — system, pre-built, and shared VTK).
* The fedora-clang ABI fix is validated end to end: the CI `fedora-clang`
  leg checks the package with clang + libc++ and asserts the libc++ archive
  is selected, and an R-hub `clang23` run on R-devel that replicates CRAN's
  clang 23.1.7 / libc++ setup reports `Status: OK` on the full check, with
  tests and vignettes passing.
* Pre-built-archive audits run in the exact containers CRAN uses for
  linux-arm64 and musl (Alpine): install the source tarball, assert the
  correct archive is selected, run the test suite, and compile/link/run a
  C++ smoke program against the real archives.
* Archive build gates: whole-archive link check, macOS deployment target
  asserted per job (`minos 11.0` for x86_64, `minos 13.0` for arm64), libc++
  archive asserted free of libstdc++-ABI symbols.
* R-hub CRAN checks run at each release candidate.
* The downstream package workflow (`downstream-check`) and the `riot-check`
  workflow (CRAN's failing checks for riot against this release) are green
  on main.

## Notes

* `NeedsCompilation: yes` (since the 0.3.1 development cycle, in
  response to tractoverse/riot#27): the package ships a minimal C source file
  with an `R_init_rvtk` entry point, so packagers build per architecture and
  the install-time `configure` script selects the correct pre-built VTK 9.7.2
  static libraries (downloaded from a GitHub release when no suitable system
  VTK is found, a documented requirement since v0.1.0). The relevant CRAN
  platforms plus an arm64 Ubuntu 22.04 container are exercised on every push
  via the `prebuilt-audit` workflow.

## Submission notes (v0.3.1)

* Submission tarball: `rvtk_0.3.1.tar.gz`, built and checked locally
  (0 errors, 0 warnings; see the check results above).
* The v9.7.2 GitHub release assets were rebuilt and republished as part of
  this release: linux x86_64 and aarch64 archives on the Ubuntu 22.04
  baseline, and the macOS x86_64 archive with a 11.0 deployment target.
  All three `prebuilt-audit` legs (arm64-ubuntu2204, fedora-clang,
  alpine-musl) pass against the published archives.
* Tag `v0.3.1` only after CRAN approves this submission.

## Submission notes (v0.3.0)

* Submission tarball: `rvtk_0.3.0.tar.gz`, built and checked locally
  (0 errors, 0 warnings, 1 pandoc-related NOTE; see above).
* The reviewer and maintainer notes below retain the 0.2.0 rhub findings
  for traceability; every issue listed there shipped fixed in 0.3.0.
* CI status on main (commit `ebf1443d2a`, merge of the final fix):
  all workflows green, including `prebuilt-audit` (Fedora clang + libc++
  leg), `R-CMD-check`, `riot-check`, and `downstream-check`.
* Tag `v0.3.0` only after CRAN approves this submission.

## Resubmission notes (v0.2.0, post-Rhub — retained for reference)

The rhub runs of 0.2.0 raised four issues, all resolved in 0.3.0:

1. **Downstream undefined-symbol failures (#14).** `vtkFiltersExtraction`
   depends on `vtkParallelDIY`, `vtkParallelCore`, and `vtkFiltersHyperTree`,
   which were missing from the curated default `modules` list. The pre-built
   bundles always contained the full VTK library; 0.3.0 ships every buildable
   module and `use_rvtk()` links **all** bundled modules by default
   (`modules = NULL`), which cannot fail with missing-module symbols.
2. **Pre-built ABI constraints (#15).** The GCC/libstdc++-built archives broke
   consumers using clang `-stdlib=libc++` or newer GCC. 0.3.0 adds a
   `*-linux-x86_64-libcxx` archive built with clang + libc++, selected by
   configure when the compiler targets libc++, and asserts at build time that
   it is free of libstdc++-ABI symbols.
3. **macOS deployment target (#16).** Older macOS archives carried
   `LC_BUILD_VERSION minos 26.0`. The build workflow passes
   `-DCMAKE_OSX_DEPLOYMENT_TARGET=13.0` for both macOS jobs and asserts the
   resulting `minos 13.0` before packaging.
4. **Valgrind "definitely lost" report (#17).** ~1.5 KB of VTK pipeline
   internals are reported as lost; inherent to the static build. A suppression
   file ships at `inst/valgrind/vtk.supp` and is documented in the vignette.
