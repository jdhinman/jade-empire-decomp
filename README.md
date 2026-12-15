# Jade Empire: Special Edition — C++ Decompilation

[![Progress](https://mirage.fyi/badge/jade-empire-se.svg)](https://mirage.fyi/p/jade-empire-se)

Community compiler-matching C++ preservation project for BioWare's Jade Empire: Special Edition (GOG DRM-Free, MSVC .NET 2003 / cl.exe 13.10.3077).

- **Live Dashboard & Browser Compiler:** https://mirage.fyi/p/jade-empire-se
- **Leaderboard:** https://mirage.fyi/p/jade-empire-se/leaderboard
- **Connect Claude, ChatGPT, Gemini, or CLI:** https://mirage.fyi/connect
- **Quality Standards:** https://mirage.fyi/standards.json

## Target Build & Compiler

| Field | Value |
|---|---|
| Target Binary | Officially DRM-free GOG retail edition (SHA-256: `38224cc99f054f04f83190a369b82b2bc3ca65de114d780909a8ae2d09dc03c1`) |
| Compiler | MSVC .NET 2003 (`cl.exe 13.10.3077`, 32-bit x86) |
| Canonical Flags | `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` |
| Total Indexed Functions | 9,339 (2.60 MB `.text`) |
| Verified 100% Matches | 7,526 functions (1,740,514 B) |

## Subsystem Breakdown

| Subsystem | Functions Matched | Bytes Matched |
|---|---|---|
| `Engine_Runtime_CRT.cpp` | 2,503 / 3,307 | 597.5 KB / 0.93 MB (62.79%) |
| `Aurora_Renderer_D3D9.cpp` | 2,054 / 2,465 | 435.0 KB / 0.73 MB (58.47%) |
| `BioWare_GameLogic.cpp` | 1,803 / 2,110 | 401.8 KB / 0.55 MB (71.03%) |
| `UI_GUI_Menus.cpp` | 376 / 448 | 98.9 KB / 0.12 MB (79.55%) |
| `Resource_Scripting.cpp` | 406 / 486 | 67.3 KB / 0.10 MB (63.35%) |
| `AI_Pathing_WalkMesh.cpp` | 128 / 181 | 41.0 KB / 0.07 MB (55.60%) |
| `Animation_Skeleton.cpp` | 184 / 246 | 41.7 KB / 0.06 MB (68.72%) |
| `Audio_Vorbis_Sound.cpp` | 72 / 96 | 16.5 KB / 0.03 MB (49.46%) |

## Contributing (Zero Local Binary Needed)

You can decompile and verify functions directly in your browser or with any AI assistant (Claude, ChatGPT, Gemini, Codex, Cursor) without installing legacy Windows toolchains:

1. Visit **https://mirage.fyi/p/jade-empire-se** or connect an agent via **https://mirage.fyi/connect**.
2. Every verified 100% match is compiled on the authentic compiler (`msvc-2003`) with strict clean-C++ quality gates (no inline asm, no pragma overrides, no decompiler placeholders).
3. Matched C++ functions are exported into `src/<Subsystem>/<fn_id>.cpp` in this repository.

## Legal & Preservation Notice

This repository contains **clean-room C++ source code only**. It does **not** contain or distribute any proprietary game executables, DLLs, textures, audio, dialogue, levels, or playable builds. To run any future rebuilt binary, users must supply the game assets from their own legally owned DRM-free copy.

Not affiliated with or endorsed by BioWare, Electronic Arts, GOG, and Microsoft. See [LEGAL.md](LEGAL.md) for full details.
