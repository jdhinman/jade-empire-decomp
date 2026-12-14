// Function: je_crt_006df650
// Address:  0x006df650 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:18.335Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df650
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitEmptyGlobalString in Engine_Runtime_CRT.cpp (.CRT$XCU startup table). Constructs the global CExoString at 0x0076C5B8 from the empty string literal "" via CExoString::CExoString(const char*) (0x006534B0) and registers its destructor thunk (0x006E0240) with CRT atexit (0x006B2D68).
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (CRT _PVFV initializer).
 * - Target global: 0x0076C5B8 initialized with "" (0x006E1635).
 * - Teardown thunk: 0x006E0240 registered via atexit.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes "", loads 0x0076C5B8 into ECX, and calls CExoString::CExoString(const char*).
 * 2. Registers DestroyEmptyGlobalString via atexit, cleans 4 bytes with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the 27-byte MSVC 7.1 /O2 dynamic initializer cleanly.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CExoString12 {
public:
    void Construct(const char* szSource);
};

extern CExoString12 g_sEmptyDefault;
extern void __cdecl DestroyEmptyGlobalString();

void __cdecl DynamicInitEmptyGlobalString() {
    g_sEmptyDefault.Construct("");
    atexit(DestroyEmptyGlobalString);
}
