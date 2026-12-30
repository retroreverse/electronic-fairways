# Electronic Fairways (`SFAELF.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Electronic Fairways |
| **DLL / Binary ID(s)** | `SFAELF.DLL` |
| **Version(s)** | 1.00 (3 DOS releases + NT) |
| **DOS Platform** | Yes (BC++ 3.1/4.52/5.0 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (3 DOS releases) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (19 merged files, 1 DOS-only, 0 NT-only) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.
