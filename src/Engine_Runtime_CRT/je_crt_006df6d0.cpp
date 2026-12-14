// Function: je_crt_006df6d0
// Address:  0x006df6d0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:29:19.548Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df6d0
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitArtRootPath in Engine_Runtime_CRT.cpp (.CRT$XCU startup table). Constructs the global CExoString at 0x0076C93C from the literal "HD0:art" (0x006EC81C) via CExoString::CExoString(const char*) (0x006534B0) and registers its teardown thunk (0x006E02E0) with atexit (0x006B2D68).
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (CRT _PVFV initializer).
 * - Target global: 0x0076C93C initialized with "HD0:art".
 * - Teardown thunk: 0x006E02E0 registered via atexit.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes "HD0:art", loads 0x0076C93C into ECX, and invokes CExoString::CExoString(const char*).
 * 2. Calls atexit(DestroyArtRootPath), pops ECX, and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the 27-byte MSVC 7.1 /O2 dynamic initializer cleanly.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CExoString12 {
public:
    void Construct(const char* szSource);
};

extern CExoString12 g_sArtRootPath;
extern void __cdecl DestroyArtRootPath();

void __cdecl DynamicInitArtRootPath() {
    g_sArtRootPath.Construct("HD0:art");
    atexit(DestroyArtRootPath);
}
