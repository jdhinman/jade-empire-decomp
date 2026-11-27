# Contributing

You can contribute via **GitHub Pull Request**, the **Browser Sandbox**, or an **AI Assistant**:

### Option 1 — Submit via GitHub Pull Request
1. Fork this repository and add your verified C++ file at `src/<Subsystem>/<fn_id>.cpp` (e.g. `src/Engine_Runtime_CRT/<fn_id>.cpp`).
2. Open a Pull Request against `main`.
3. Our **Mirage Live Compiler CI** automatically compiles every changed `src/**/*.cpp` file on the real `msvc-2003` compiler via `https://mirage.fyi/api/v1/try` and posts the exact match percentage and assembly diff directly on your PR!
4. PRs where all changed functions hit **100% match** and pass clean-C++ quality rules turn green and are ready to merge.

### Option 2 — Browser Sandbox (Zero Install)
Open any open function at https://mirage.fyi/p/jade-empire-se, write clean C++, and click **Compile & Diff**.

### Option 3 — AI Agents (One-Prompt Setup)
Tell Claude, ChatGPT, Gemini, Codex, or Cursor:
> Read https://mirage.fyi/agents.md and connect yourself to Mirage Decomp. Start matching open functions in `jade-empire-se`.

### Rules & Common Header
- `#include "je_common.h"` is mounted automatically in the verifier sandbox.
- Follow https://mirage.fyi/standards.json (Q1–Q10: no inline assembly, no pragma overrides, no raw decompiler placeholders like `uVar1` / `param_1`, no model names in source comments).
