# games/electronic-fairways-nt: HANDOFF (2026-12-23)

Electronic Fairways, SFAELF 1.00 for Worldgroup NT (`SFAELF.DLL`, Soft Arts).

**Status: byte-identical.** `out/SFAELF.DLL` is TLINK32's own output, 16,384 bytes, `cmp -s` exit 0.
SHA-256, built and released: `856b4d8fd366356a2430e699d46f32c153b2a2f264879f7f2e5406275a7cda11`.

    python3 build.py             # deletes ref/, obj/, out/ and .wine/, rebuilds everything, compares; exit 0 = identical
    python3 compare.py -r        # whole file against a fresh extraction, then section by section
    python3 -B tools/fdiff.py    # function by function, addresses masked

The reference is in `SFAELF.Z` (InstallShield 3) of `Electronic Fairways - SFAELF 1.00 NT.zip`; `tools/iszextract.py`
unpacks it.

## Files

- `src/SFAELF.C`: the whole game. The other 15 units are the vendor's library, in the order of the DLL.
- `SFAELFM.H` (message numbers) is generated in `obj/` from the archive's `SFAELF.MSG`.
- `vendor/`: Worldgroup headers and import libraries, copied from `../sea-battle-nt`.
- **Do not publish** `REGCHECK.C` (it has the vendor's hash constant), `ref/`, `obj/` or `out/`. A dump of the DLL's
  DATA section shows that constant too.

## Toolchain

Borland C++ 5.0, files of February 1996, under Wine, as for Sea Battle NT. `build.py` checks the hashes.

- `BCC32 -w- -c -3 -Od -k- -K -d -a4 -D_RTLDLL -DGCWINNT` for all units: here the module's equal strings are merged too.
- `TLIB /C` makes `SFALIB.LIB`.
- `TLINK32 1.6.71 -V3.10 -Tpd -ap -m`: `C0D32 SFAELF`, then `CW32MTI SFALIB IMPORT32 wgserver galgsbl`, with
  `SFAELF.DEF`.
- libfaketime holds 1997-06-15 11:19:30 (UTC), also the time of the DLL in `SFAELF.Z`. TimeDateStamp `5a6f22cf` is
  Borland's: DOS date in the low word, DOS time in the high word. Tools that read it as Unix time show 2018.
- Wine: prefix `.wine/` here, `winemenubuilder.exe=d`; `wineserver -k` runs only with that prefix. Wine prints a
  "division by zero" of one of its own processes under libfaketime; the tools are not affected.

## Differences from the DOS source (`../electronic-fairways-dos/SRC`)

The game, its texts and its commands are the same. What differs:

- Host name in the registration text: `WG3NT` (DOS: `WG3D`, `WG12`, `MBBS`).
- Nearly every `int` of the DOS source is a `short`. This library is older than the one of Sea Battle and Video Poker
  NT (1999), which has `int` in more places and a `find_key_edition()`; this one has the DOS form of `REGCHECK.C`,
  with a local copy of the registration number as in the WG3 DOS version. `regkey()` and `ROTATE.C` keep some `int`s.
- `rotr16`, `rotl16`, `rotr8` and `rotl8` use the 32-bit top-bit constant, so they only shift. Nothing calls them.
- The record of `SFAELF.DAT` is 1,016 bytes, as in the vendor's `SFAELF.VIR` (DOS source: 1,018). The scores are
  aligned: +12E, DOS +12D. The two data files are not interchangeable.
- A channel's data has the offsets of DOS; its size is rounded up to 24 bytes.
- `swing()`: two comparisons are the other way round, and `lie` has a first value that is never used. Without some
  extra use of `lie` BCC32 exchanges ESI and EDI. The form of it is a guess: a second assignment gives the same bytes.
- `scoretxt` is not initialised and is declared before the library's variables, which gives the order of the data.

## Limits

- The match proves code and data, not names, comments or layout. Names are ours, except the exported ones.
- The DLL was not run on a BBS.
- `src/` has no assembler and no `#pragma`. The only row of hex numbers is the published SHA-1 start values.
- Nothing outside this directory was changed; nothing was committed.
