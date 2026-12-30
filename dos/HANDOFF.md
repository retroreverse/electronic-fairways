# SFAELF.DLL — Electronic Fairways 1.00 for DOS (Soft Arts, formerly Logicom)

The three DOS releases are rebuilt byte for byte from one set of C sources (`SRC/`).

| target | archive | size | SHA-256 | `cmp -s` |
|---|---|---|---|---|
| `wg3` (Worldgroup 3 DOS) | `Electronic Fairways - SFAELF 1.00 DOS [ef8595].zip` | 26,116 | `ebae60eea0ced85aae30af52b3bf3a41d390072875686541ce6cd0f1e4a0285c` | 0 |
| `wg12` (Worldgroup 1/2 DOS) | `Electronic Fairways - SFAELF 1.00 DOS [1badd0].zip` | 25,370 | `6a91e7a1e6c7504c741579016c373f744f8746de7b6552cdfdf79f9425c46219` | 0 |
| `mbbs` (The Major BBS 6.25) | `Electronic Fairways - SFAELF 1.00 DOS [628250].zip` | 25,242 | `39903748f14140f82e89d9c004db58b0b1a872b8dea551aeff9b2146d8658414` | 0 |

    python3 build.py [wg3] [wg12] [mbbs]     clean rebuild + cmp (default: all; exit 0 = all identical)
    python3 compare.py [wg3] [wg12] [mbbs]   sizes, hashes, and every segment and relocation
    python3 tools/fdiff.py wg3 [_NAME]       differing instructions per function (none when identical)

`build.py` deletes `build/<target>/work` and the old DLL first and takes the reference DLL out of the vendor's
archive (`SFAELF.ZIP` inside it) for every build. Output: `build/<target>/SFAELF.DLL` and `.MAP`. The DLL is what
TLINK wrote; nothing is patched afterwards. The builds were only compared, not run on a BBS.

## Toolchain

| | wg3 | wg12 | mbbs |
|---|---|---|---|
| compiler | Borland C++ 5.0 | Borland C++ 4.52 | Borland C++ 3.1 |
| linker | TLINK 7.1 | TLINK 7.00 (writes 6.1) | TLINK 5.1 |
| extender | Phar Lap 286 SDK 3.1: FPDMY, PHAPI | the same + its C0PHDLL.OBJ | the same + its C0PHDLL.OBJ (BC3) |
| host SDK | Worldgroup 3.00: headers, .DEF through IMPLIB | Worldgroup 1/2: headers, GALIMP, GSBLIMP | Major BBS 6.2: headers, GALIMP, GSBLIMP |
| start-up | **reconstructed `C0WGDLL.OBJ`** (TASM 4.0) | as shipped | as shipped |

Compiler options come from the SDKs (`GCRULES.MAK`, `MAKDLL.CFG`), mainly `-2 -P-c -d -mh! -h -Tt -K -c -Ob -Oe -Os
-k- -Ol -Op`; `-g` is replaced by `-g0`. Linker: `/m /n /s /Twd`.

**Start-up object (wg3).** The start-up object that Galacticomm shipped for BC 5 (`bc5\lib\c0phdll.obj`) has not been
found. The wg3 build uses the reconstruction made for the other WG 3.00 DOS modules,
`dedos/research/dos-gsbl-wg3/src96/c0wgdll.asm`. It is assembly, but it stands in for a file of the SDK and is not
game code. `build.py` checks the hash of its source, adds an empty FARORDER segment and the public name BCC286_EXE to
a staged copy, and checks the hash of the object.

**Library order.** The vendor's own units are linked from a library, `SFALIB.LIB`, between MATHH and the host's
import libraries. In the mbbs build this shows: with SFALIB last, TLINK 5.1 puts 16 zero bytes in front of the first
code segment, which the released DLL does not have; with SFALIB first, the data segments are in another order.

## Sources

`SFAELF.C` is the whole game. The other units are the vendor's library, in the order of the DLL; most are shared with
`blox-dos`, `sea-battle-dos` and `video-poker-dos`. POWER and ISQRT are new here. `HOST.H` has the host interface:
the sources use the WG3 names and it maps them to the Btrieve routines of the older hosts.

The names of functions, variables and fields that the DLL does not export are ours. No assembly, `__emit__` or
pragmas and no byte tables in the C code.

What the bytes showed:

- The course is a two-dimensional `int` array. An array of structures gives other code in BC 4.52 and 3.1.
- `elf_sttrou()`, empty input: the DLLs load `usrptr` there without using it. A `switch` with only a `default:`
  gives exactly that. What the vendor's switch looked like is unknown.

Worth knowing about the released DLLs (all kept):

- `power()` squares its result at every step, so it is wrong for exponents above 2. The game only asks for squares.
- A demo (no valid registration) ends after the first hole.

Registration codes and the values of `.MSG` options are not in the sources or in this file. `SRC/REGCHECK.C` holds
the vendor's check itself, as the DLL does.

`ref/` holds the three archives, extracted, and the three reference DLLs. The archives and toolchains were not
changed, and nothing was committed.
