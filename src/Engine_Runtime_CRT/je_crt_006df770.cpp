// Function: je_crt_006df770
// Address:  0x006df770 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:21.717Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df770
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitStartModuleTag in Engine_Runtime_CRT.cpp (.CRT$XCU startup table). Constructs the global CExoString at 0x0076C9C4 from "start" (0x006E2D88) via CExoString::CExoString(const char*) (0x006534B0) and registers its teardown thunk (0x006E0360) with atexit (0x006B2D68).
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (CRT _PVFV initializer).
 * - Target global: 0x0076C9C4 initialized with "start".
 * - Teardown thunk: 0x006E0360 registered via atexit.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes "start", loads 0x0076C9C4 into ECX, and calls CExoString::CExoString(const char*).
 * 2. Calls atexit(DestroyStartModuleTag), pops ECX, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the 27-byte MSVC 7.1 /O2 dynamic initializer cleanly.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CExoString12 {
public:
    void Construct(const char* szSource);
};

extern CExoString12 g_sStartModuleTag;
extern void __cdecl DestroyStartModuleTag();

void __cdecl DynamicInitStartModuleTag() {
    g_sStartModuleTag.Construct("start");
    atexit(DestroyStartModuleTag);
}
