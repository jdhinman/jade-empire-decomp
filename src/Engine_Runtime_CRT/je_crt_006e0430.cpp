// Function: je_crt_006e0430
// Address:  0x006e0430 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:52.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0430
/*
 * Notes:
 * DestroyGlobalEntryArray9 is a CRT atexit cleanup thunk generated for a static/global 9-element array of 48-byte (0x30) objects in the global data segment. Using the __cdecl convention with zero parameters (ret), it invokes the MSVC runtime helper __ehvec_dtor (__stdcall) to run the destructor on all 9 elements in reverse order at program termination.
 * 
 * It passes the array base address, element stride of 0x30 (48) bytes, element count of 9, and the per-element destructor function pointer to __ehvec_dtor, which cleans up all 16 bytes of stack arguments under __stdcall.
 * 
 * Under MSVC 7.1 /O2, calling the __stdcall vector destructor helper directly produces the exact 6-instruction thunk (four pushes, call, ret) matching all 20 bytes.
 */

extern "C" void __stdcall EhVecDtor(void* pArray, unsigned int nElemSize, int nCount, void (__cdecl *pDtor)(void*));
extern void __cdecl DestroyEntryElem(void* pElem);
extern unsigned char g_aGlobalEntries9[9 * 0x30];

void __cdecl DestroyGlobalEntryArray9() {
    EhVecDtor(g_aGlobalEntries9, 0x30, 9, DestroyEntryElem);
}
