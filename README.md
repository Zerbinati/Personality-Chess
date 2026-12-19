# Personality

Personality is a UCI chess engine derived from Stockfish and developed further by M.Z.
Its general engine code is licensed under the GNU General Public License, version 3
or (at your option) any later version. See [LICENSE](LICENSE).

This release-candidate source tree retains the engine's full profile-loading,
evaluation, search, experience and opening-book implementation. The individual
personality profiles and opening-book data are distributed separately. They are
not needed to build or run the neutral engine. Their provenance and independent
licensing must be reviewed before distribution.

## Build from source

Requirements: GNU Make, a C++17 compiler, a POSIX-compatible shell, and the
platform's standard development libraries. The existing GNU Makefile also
contains architecture and profile-guided optimization options.

Linux / GCC (portable x86-64 example):

```sh
cd src
make -j build ARCH=x86-64 COMP=gcc
```

By default the executable is named `personality` (or `personality.exe` on
Windows) and reports `id name Personality` and
`id author M.Z and the Stockfish developers (see AUTHORS file)` over UCI.

To compile a named variant from the same source:

```sh
make -j build ARCH=x86-64 COMP=gcc PERSONALITY="A. Alekhine" EXE=Alekhine
make -j build ARCH=x86-64 COMP=gcc PERSONALITY="J. Capablanca" EXE=Capablanca
```

For Windows, use a MinGW-w64 environment with GNU Make (example commands;
Windows builds are pending validation):

```sh
make -j build ARCH=x86-64 COMP=mingw PERSONALITY="A. Alekhine" EXE=Alekhine.exe
```

The `PERSONALITY` argument changes only the UCI display name and must be a
nonempty single-line string without double quotes or backslashes. The
`EXE` argument selects the output filename (use a filename without spaces).
Changing the name recompiles the identity translation unit and relinks.
Run `make clean` before changing the compiler, architecture or optimization
flags, and do not run separate builds concurrently in the same source directory.

The executable name and UCI name do not automatically select a profile.
The engine starts with the neutral profile unless a profile is selected
through UCI. Make sure a GUI or preset loads the intended profile.

## Loading a profile

Copy the profile into `perGM/`, preserving its category subdirectory, and
its referenced book into `Book/`, both relative to the engine executable.
For example:

```text
Alekhine.exe
perGM/attackers/Alekhine.json
Book/alekhine.bin
```

Use the engine's existing UCI option:

```text
uci
setoption name Load Personality value attackers/Alekhine
isready
```

Set `Load Personality` to `<empty>` to restore the neutral profile.
See [Personality Parameters V2](docs/PERSONALITY_PARAMETERS_V2.md) for the
original technical notes. The historical validation results in that document
are not new test results for this release candidate.

## Source and distribution

When distributing a binary of this GPL-covered engine, supply the complete
corresponding source or a clear link to the exact source revision and build
parameters, without an additional charge for access to the source. Preserve
all copyright and license notices and include the applicable license texts
with binary distributions. Do not restrict the rights granted by the GPL.
Include the original AUTHORS and third-party notices before release.

Upstream project: https://github.com/official-stockfish/Stockfish

Original source archive did not include the upstream AUTHORS file or the
complete historical notices. These must be restored from the actual original
license package, not reconstructed from guesses. See
[release checklist](docs/RELEASE_CHECKLIST.md). **This is a release candidate,
not yet approved for public distribution.**
