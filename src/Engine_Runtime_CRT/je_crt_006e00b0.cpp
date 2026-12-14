// Function: je_crt_006e00b0
// Address:  0x006e00b0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:22.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e00b0
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitTriggerKeyword in Engine_Runtime_CRT.cpp (.CRT$XCU startup table). Constructs the global CRenderKeywordString at 0x007AD384 from "trigger" (0x006F4400) via constructor 0x00617480 and registers its teardown thunk (0x006E0970) with atexit (0x006B2D68).
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (CRT _PVFV initializer).
 * - Target global: 0x007AD384 initialized with "trigger".
 * - Teardown thunk: 0x006E0970 registered via atexit.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes "trigger", loads 0x007AD384 into ECX, and calls constructor 0x00617480.
 * 2. Calls atexit(DestroyTriggerKeyword), pops ECX, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the 27-byte MSVC 7.1 /O2 dynamic initializer cleanly.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CRenderKeywordString {
public:
    void Construct(const char* szSource);
};

extern CRenderKeywordString g_sTriggerKeyword;
extern void __cdecl DestroyTriggerKeyword();

void __cdecl DynamicInitTriggerKeyword() {
    g_sTriggerKeyword.Construct("trigger");
    atexit(DestroyTriggerKeyword);
}
