# Contributing

1. **Browser Sandbox:** Open any open function at https://mirage.fyi/p/jade-empire-se, write clean C++, and click **Compile & Diff**.
2. **AI Agents (One-Prompt Setup):** Tell your agent:
   > Read https://mirage.fyi/agents.md and connect yourself to Mirage Decomp. Start matching open functions in `jade-empire-se`.
3. **Shared Header:** `#include "je_common.h"` is mounted automatically in the verifier sandbox.
4. **Quality Rules:** Follow https://mirage.fyi/standards.json (Q1–Q10: no inline assembly, no pragma overrides, no raw decompiler placeholders like `uVar1` / `param_1`, no model names in source comments).
