# Regression test for tractoverse/riot#27.
#
# rvtk used to declare `NeedsCompilation: no` while shipping CPU-family-
# dependent static VTK libraries (via the pre-built fallback).  Package
# managers (Debian, r2u) then treated it as portable -- build once, reuse on
# every architecture -- which made arm64 systems install an amd64-built
# package.  The package now declares `NeedsCompilation: yes` and ships a
# minimal native routine so every architecture compiles its own binary.

library(rvtk)

# ── DESCRIPTION: the package must require compilation ────────────────────────
dcf <- read.dcf(system.file("DESCRIPTION", package = "rvtk"))
expect_equal(
  unname(dcf[1, "NeedsCompilation"]),
  "yes",
  info = "NeedsCompilation must be 'yes': the pre-built archives are CPU-family dependent"
)

# ── The native stub is present and a package-version symbol is registered ────
# The stub refuses to load unless R found the registered routine (this also
# fails loudly on platforms where src/rvtk.c did not compile).
expect_identical(
  unname(.Call("rvtk_stub_version", PACKAGE = "rvtk")),
  "rvtk-native-v1"
)

# ── The shared object is actually loadable (the #27 load path) ───────────────
dll <- getLoadedDLLs()[["rvtk"]]
expect_false(is.null(dll), info = "rvtk must load its native shared object")
