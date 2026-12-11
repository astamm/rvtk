# rvtk: Bindings for the Visualization Toolkit ('VTK')

Makes the Visualization Toolkit ('VTK') available to R packages so their
C++ code can link against it without requiring users to install 'VTK'
manually. When no suitable system installation is found, pre-built
static libraries are downloaded automatically. Downstream packages
declare 'Imports: rvtk' and obtain the correct compiler and linker flags
at install time from CppFlags(), LdFlags(), and LdFlagsFile(); the
use_rvtk() helper writes all required build-time files in one step.
Pre-built libraries cover all VTK modules that can be built without
external dependencies, and downstream packages can opt in to linking
only the modules they need.

## See also

Useful links:

- <https://github.com/astamm/rvtk>

- <https://astamm.github.io/rvtk/>

- Report bugs at <https://github.com/astamm/rvtk/issues>

## Author

**Maintainer**: Aymeric Stamm <aymeric.stamm@cnrs.fr>
([ORCID](https://orcid.org/0000-0002-8725-3654)) \[copyright holder\]

Authors:

- Aymeric Stamm <aymeric.stamm@cnrs.fr>
  ([ORCID](https://orcid.org/0000-0002-8725-3654)) \[copyright holder\]
