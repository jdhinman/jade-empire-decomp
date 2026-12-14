// Function: je_crt_006dffe0
// Address:  0x006dffe0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:25:31.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dffe0
/*
 * Notes:
 * Static C++ dynamic initializer (`InitGlobalStringTable`) in `Engine_Runtime_CRT.cpp` (VA 0x006dffe0, 39 bytes), registered in the CRT `.CRT$XCU` static initialization table to construct a global 5,000-element array of 12-byte string-table entries before `WinMain` and schedule its teardown at process exit.
 * 
 * Calling convention & layout: Standard `__cdecl` void initializer with zero parameters (`ret`). Operates on the static array `g_aGlobalStringTable` at VA `0x0079e910` containing `5000` (`0x1388`) `CExoStringEntry` elements, each `12` (`0xc`) bytes wide (`m_sString`, `m_nBufferLength`, and a 4-byte metadata field).
 * 
 * Algorithm & side effects: Calls the CRT vector-constructor iterator `__ehvec_ctor` (VA 0x006b2876, `__stdcall`) with `(0x0079e910, 0xc, 0x1388, 0x00614a30, 0x005a1a50)` to default-construct all 5,000 entries using the element constructor at `0x00614a30` and unwinding via `CExoString::~CExoString` (`0x005a1a50`) if an exception occurs mid-construction. Upon completion, registers the corresponding destruction thunk (`0x006e0850`) with CRT `atexit` (VA 0x006b2d68, `__cdecl`) so the array is destroyed during process shutdown.
 * 
 * Edge cases & invariants: Executed once during CRT startup (`_initterm`). If any element constructor throws, `__ehvec_ctor` destroys all previously constructed elements in reverse order before propagating the exception, and `atexit` is never registered.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), the five arguments to `__stdcall` `__ehvec_ctor` are pushed right-to-left and callee-cleaned, while the single 4-byte argument to `__cdecl` `atexit` is cleaned up with the 1-byte `pop ecx` peephole optimization instead of `add esp, 4` immediately before `ret`.
 */

#include "je_common.h"

struct CExoStringEntry {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nReserved;

    CExoStringEntry();
    ~CExoStringEntry();
};

extern CExoStringEntry g_aGlobalStringTable[5000];

typedef void (*AtExitCallback)();
typedef void (__stdcall *EhVecCtorFn)(void* pArray, uint32_t nElemSize, int32_t nCount, void* pCtor, void* pDtor);

extern "C" void __stdcall ConstructObjectArray(void* pArray, uint32_t nElemSize, int32_t nCount, void* pCtor, void* pDtor);
extern "C" int __cdecl RegisterAtExit(AtExitCallback pCallback);
extern "C" void ConstructStringEntry();
extern "C" void DestroyStringEntry();
extern "C" void DestroyGlobalStringTable();

void InitGlobalStringTable() {
    ConstructObjectArray(g_aGlobalStringTable, sizeof(CExoStringEntry), 5000, (void*)ConstructStringEntry, (void*)DestroyStringEntry);
    RegisterAtExit(DestroyGlobalStringTable);
}
