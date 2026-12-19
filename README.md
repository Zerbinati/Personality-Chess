# Personality

Personality is a UCI chess engine derived from Stockfish and developed further by M.Z.
Its general engine code is licensed under the GNU General Public License, version 3
or (at your option) any later version. See [Copying.txt](Copying.txt) (also provided as [LICENSE](LICENSE)).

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
The loaded JSON profile defines the playing style, Elo and optional opening book.

## Source and distribution

When distributing a binary of this GPL-covered engine, supply the complete
corresponding source or a clear link to the exact source revision and build
parameters, without an additional charge for access to the source. Preserve
all copyright and license notices and include the applicable license texts
with binary distributions. Do not restrict the rights granted by the GPL.
The original Stockfish credits and the Personality-specific contributor are listed
in [AUTHORS](AUTHORS). Preserve the included third-party notices.

Upstream project: https://github.com/official-stockfish/Stockfish

For each distributed binary, record the exact Git commit or release tag,
compiler, architecture, build flags and the PERSONALITY and EXE arguments.
The binary package should include the GPL license, the applicable third-party
notices and a SOURCE.txt identifying its corresponding source. Windows builds
should be validated before the corresponding package is released.
