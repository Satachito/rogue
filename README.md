# Rogue: Exploring the Dungeons of Doom — C++17 edition

[![License](https://img.shields.io/badge/license-BSD-blue.svg)](LICENSE.TXT)

**Rogue** is the classic dungeon-crawling game that gave the roguelike genre its
name. This tree is Rogue 5.4.4 ported from K&R-era C to **C++17**, built with
**CMake**, with a set of long-standing bugs fixed and regression tests added.

**Original authors:** Michael Toy, Ken Arnold and Glenn Wichman (1980-1983, 1985, 1999)

The gameplay, the rules, the random level generator and the save-file layout
are those of 5.4.4. What changed is the language, the build, and the bugs
listed [below](#bugs-fixed-in-this-port).

---

## Quick start

```bash
cmake -S . -B build
cmake --build build
./build/rogue
```

Run the regression tests with:

```bash
ctest --test-dir build --output-on-failure
```

### Prerequisites

* A C++17 compiler (GCC 8+, Clang 7+, Apple Clang)
* CMake 3.16+
* ncurses **development** package
  * Debian/Ubuntu: `sudo apt-get install build-essential cmake libncurses-dev`
  * Fedora/RHEL: `sudo dnf install gcc-c++ cmake ncurses-devel`
  * macOS: `xcode-select --install && brew install cmake` (the system ncurses works)
  * FreeBSD: `pkg install cmake`

### Build options

Pass these to the first `cmake` command as `-D<OPTION>=<value>`:

| Option | Default | Meaning |
| --- | --- | --- |
| `ROGUE_PROGRAM_NAME` | `rogue` | Name of the executable |
| `ROGUE_SCOREFILE` | `rogue.scr` | Score file path |
| `ROGUE_LOCKFILE` | `rogue.lck` | Score lock file path |
| `ROGUE_NUMSCORES` / `ROGUE_NUMNAME` | `10` / `Ten` | Size of the score table |
| `ROGUE_ALLSCORES` | `ON` | Keep every score, not just one per user |
| `ROGUE_WIZARD` | `OFF` | Build wizard (debug) mode (`MASTER`) |
| `ROGUE_SANITIZE` | `OFF` | Build with AddressSanitizer + UBSan |
| `ROGUE_TESTING` | `OFF` | Honour the `SEED` / `ROGUE_TEST_WIZARD` env vars (automated play tests) |
| `ROGUE_BUILD_TESTS` | `ON` | Build `rogue_tests` and register it with CTest |

Install with `cmake --install build` (binary, man page and docs).

---

## Playing

```bash
./build/rogue              # new game
./build/rogue -r           # restore from the default save file (~/rogue.save)
./build/rogue file.save    # restore from a given save file
./build/rogue -s           # show the score table
```

Options can be set in the `ROGUEOPTS` environment variable, for example
`ROGUEOPTS="name=Rodney,fruit=mango,noterse,jump,inven=clear"`, or in the game
with `o`. Press `?` in the game for the command list. The full guide is
`doc/rogue.doc.in` (installed as `rogue.doc`, together with the `rogue(6)` man
page).

---

## Project layout

```
CMakeLists.txt        build, options, tests
src/config.h.cmake    platform probes -> config.h
src/rogue.h           game data structures, constants, prototypes
src/extern.h          platform layer declarations
src/*.cpp             the game (one file per subsystem, as in 5.4.4)
tests/unit_tests.cpp  regression tests for the bugs fixed in this port
doc/*.in              manual, man page, HTML guide
```

### What the port changed

* **C++17 throughout.** `register`, K&R-style prototypes and implicit
  `void *` conversions are gone; the `when`/`otherwise`/`until` macros became
  ordinary `case`/`default`/`while`.
* **Type-safe data.** `THING` was a `union` of a monster view and an object
  view of the same memory; reading the inactive member of a union is undefined
  in C++, so it is now one `struct`, and its field macros
  (`#define t_pos _t._t_pos` …) are real members.
* **Macros to language features.** Constants are `constexpr`; `chat()`,
  `moat()`, `on()`, `ISWEARING()`, `GOLDCALC()` and friends are inline
  functions; `hero`, `pstats`, `pack` … are references; `attach()`/`detach()`
  take `THING *&`.
* **Const-correct strings.** Every string literal is a `const char *`.
* **Ownership.** `THING`s are allocated with `new`/`delete`; item labels and
  "called" names are `std::string` (see the bug list for why).
* **Daemons.** Every daemon and fuse has the signature `void(int)`; the C code
  called some of them through mismatched function-pointer casts.
* **Build.** Autotools, `Makefile.std` and the Visual Studio project were
  replaced by CMake. The game builds warning-free with `-Wall -Wextra`.

---

## Bugs fixed in this port

Inventory corruption (the "broken inventory list" bugs):

1. **A nymph stealing from a stack corrupted the pack.** For a stack (for
   example 3 potions) the nymph code decremented the count, left the object in
   the pack and then freed it. The pack kept a dangling pointer, so the
   inventory showed garbage or the game crashed later (heap use-after-free).
2. **Picking something up with an empty pack** linked the object into the pack
   without removing it from the floor's object list. The pack and the floor
   then shared list nodes, so `i` listed floor items (without letters) and the
   two lists corrupted each other.
3. **Long item names garbled the `i` display.** A line wider than the screen
   (for example a scroll title plus a long "called" label) wrapped and was
   overwritten by the next line, and the overlay window could not be created.
   Lines are now kept inside the screen.
4. **Labels shared between split items.** "Called" labels were `malloc`ed
   `char *`s that were copied by pointer when one item was split off a stack,
   so renaming the stack freed the string the split-off item still used.
5. **Message buffer overflow.** A single message longer than the message
   buffer (for example picking up an item with a long label) overflowed it.
6. **Monsters chasing a freed object.** When a picked-up item was merged into a
   stack and freed, a monster heading for it kept a pointer into the freed
   object.
7. Picking up a group of missiles with a full pack added the count before
   checking for room, duplicating items.

Save and restore:

8. Hallucination, levitation and monster-detection timers were **not saved**,
   so a game saved while hallucinating stayed hallucinating forever.
9. Restoring the daemon list wrote one element **past the end** of the array.
10. A player or monster standing in a **passage** was saved as room `-1` and
    restored as `&rooms[-1]`, a wild pointer.
11. Read and format errors while restoring were ignored and the game played on
    with half-loaded state; a corrupt save is now rejected.
12. String reads ignored their length check (buffer overflow on a corrupt
    save), and an off-by-one let a string index point one past its table.
13. `rogue -r` called `strcpy` with overlapping arguments.
14. Overwriting an existing save file deleted the **previous** save file
    instead of the one being replaced.
15. The hang-up auto-save passed a `NULL` `FILE *` to the unlink routine when
    the save file could not be opened.
16. Write errors while saving were silent and left a truncated save.
17. The constant tables of trap and inventory-style names were overwritten
    with strings read from the save file.

Other:

18. `ROGUEOPTS` parsing read past the end of the string when the last option
    had no value (`ROGUEOPTS=name`), and an empty option name (a leading comma)
    switched on `terse`.
19. Crash when the user has no passwd entry (`getpwuid()` returns `NULL`,
    common in containers).
20. The random number generator relied on signed integer overflow (undefined
    behaviour).
21. `rogue -d` looped about four billion times when the random count was 0.
22. The fixed buffers for the home directory and save file name could
    overflow.
23. Eating the last ration of a stack leaked it, and the prompt for naming an
    item offered stale text from an earlier message as the default.
24. `msg(strerror(errno))` used a run-time string as a format string.
25. Wizard mode: `^A` could take you to level 0.

`tests/unit_tests.cpp` reproduces the inventory and save/restore bugs. With
the old code the nymph test is a heap use-after-free under AddressSanitizer,
and the empty-pack test finds floor items in the pack.

---

## License

BSD-style; see [LICENSE.TXT](LICENSE.TXT). The history of the earlier C
modernization is in [MODERNIZATION_LOG.md](MODERNIZATION_LOG.md).
