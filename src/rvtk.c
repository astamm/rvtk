/* src/rvtk.c -- minimal native code for rvtk.
 *
 * rvtk used to declare `NeedsCompilation: no` while shipping (via the
 * pre-built fallback) CPU-family-dependent static VTK libraries.  Package
 * managers treat "no compilation" as "portable / build once": Debian and
 * r2u then reused one architecture's build for every architecture, which
 * broke arm64 installs (tractoverse/riot#27).
 *
 * Compiling this file forces every platform to run rvtk's `configure` and
 * link the architecture-specific pre-built archives it selects.  The
 * routine itself is inert: it exists so the package genuinely requires
 * compilation.  The constant is intentionally NOT the R package version,
 * so this file never drifts out of sync with DESCRIPTION.
 */
#include <R.h>
#include <Rinternals.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>

SEXP attribute_visible rvtk_stub_version(void) {
    return Rf_mkString("rvtk-native-v1");
}

static const R_CallMethodDef CallEntries[] = {
    {"rvtk_stub_version", (DL_FUNC) &rvtk_stub_version, 0},
    {NULL, NULL, 0}
};

void attribute_visible R_init_rvtk(DllInfo *dll) {
    R_registerRoutines(dll, NULL, CallEntries, NULL, NULL);
    R_useDynamicSymbols(dll, FALSE);
}
