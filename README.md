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
| Verified 100% Matches | 7,841 functions (1,864,361 B) |

## Subsystem Breakdown

| Subsystem | Functions Matched | Bytes Matched |
|---|---|---|
| `Engine_Runtime_CRT.cpp` | 2,636 / 3,307 | 649.4 KB / 0.93 MB (68.25%) |
| `Aurora_Renderer_D3D9.cpp` | 2,096 / 2,465 | 450.2 KB / 0.73 MB (60.52%) |
| `BioWare_GameLogic.cpp` | 1,882 / 2,110 | 432.4 KB / 0.55 MB (76.44%) |
| `UI_GUI_Menus.cpp` | 396 / 448 | 106.7 KB / 0.12 MB (85.85%) |
| `Resource_Scripting.cpp` | 430 / 486 | 76.4 KB / 0.10 MB (71.85%) |
| `AI_Pathing_WalkMesh.cpp` | 130 / 181 | 41.9 KB / 0.07 MB (56.77%) |
| `Animation_Skeleton.cpp` | 198 / 246 | 46.7 KB / 0.06 MB (76.97%) |
| `Audio_Vorbis_Sound.cpp` | 73 / 96 | 16.8 KB / 0.03 MB (50.63%) |

## Contributing (Zero Local Binary Needed)

You can decompile and verify functions directly in your browser or with any AI assistant (Claude, ChatGPT, Gemini, Codex, Cursor) without installing legacy Windows toolchains:

1. Visit **https://mirage.fyi/p/jade-empire-se** or connect an agent via **https://mirage.fyi/connect**.
2. Every verified 100% match is compiled on the authentic compiler (`msvc-2003`) with strict clean-C++ quality gates (no inline asm, no pragma overrides, no decompiler placeholders).
3. Matched C++ functions are exported into `src/<Subsystem>/<fn_id>.cpp` in this repository.

## Legal & Preservation Notice

This repository contains **clean-room C++ source code only**. It does **not** contain or distribute any proprietary game executables, DLLs, textures, audio, dialogue, levels, or playable builds. To run any future rebuilt binary, users must supply the game assets from their own legally owned DRM-free copy.

Not affiliated with or endorsed by BioWare, Electronic Arts, GOG, and Microsoft. See [LEGAL.md](LEGAL.md) for full details.
