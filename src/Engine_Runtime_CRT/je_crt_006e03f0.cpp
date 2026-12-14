// Function: je_crt_006e03f0
// Address:  0x006e03f0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:50.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e03f0
/*
 * Notes:
 * DestroyGlobalStringArray5A is a CRT atexit cleanup thunk generated for a static/global 5-element array of 12-byte objects (such as CExoArrayList or CExoString-bearing descriptors) located in the global data segment. Using the __cdecl convention with zero parameters (ret), it invokes the MSVC runtime helper __ehvec_dtor (__stdcall) to destroy each element in reverse order.
 * 
 * It passes four arguments to __ehvec_dtor: the base address of the 5-element array, the element stride of 0x0C (12) bytes, the element count of 5, and the per-element destructor function pointer. Because __ehvec_dtor uses __stdcall, it cleans up all 16 bytes of stack arguments before returning.
 * 
 * Under MSVC 7.1 /O2, invoking the __stdcall vector destructor helper directly emits the exact 6-instruction thunk (four pushes, call, ret) matching all 20 bytes.
 */

extern "C" void __stdcall EhVecDtor(void* pArray, unsigned int nElemSize, int nCount, void (__cdecl *pDtor)(void*));
extern void __cdecl DestroyExoStringElem(void* pElem);
extern unsigned char g_aGlobalStrings5A[5 * 0xc];

void __cdecl DestroyGlobalStringArray5A() {
    EhVecDtor(g_aGlobalStrings5A, 0xc, 5, DestroyExoStringElem);
}
