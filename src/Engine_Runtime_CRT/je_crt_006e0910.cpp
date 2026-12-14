// Function: je_crt_006e0910
// Address:  0x006e0910 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:55.342Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0910
/*
 * Notes:
 * DestroyGlobalStringArray5B is a CRT atexit cleanup thunk generated for a static/global 5-element array of 12-byte objects in the renderer/engine global data segment. Using the __cdecl convention with zero parameters (ret), it invokes the MSVC runtime helper __ehvec_dtor (__stdcall) to destroy all 5 elements in reverse order at process exit.
 * 
 * It passes the array base address, element stride of 0x0C (12) bytes, element count of 5, and the per-element destructor function pointer to __ehvec_dtor, which cleans up all 16 bytes of stack arguments under __stdcall.
 * 
 * Under MSVC 7.1 /O2, calling the __stdcall vector destructor helper directly produces the exact 6-instruction thunk (four pushes, call, ret) matching all 20 bytes.
 */

extern "C" void __stdcall EhVecDtor(void* pArray, unsigned int nElemSize, int nCount, void (__cdecl *pDtor)(void*));
extern void __cdecl DestroyExoStringElem(void* pElem);
extern unsigned char g_aGlobalStrings5B[5 * 0xc];

void __cdecl DestroyGlobalStringArray5B() {
    EhVecDtor(g_aGlobalStrings5B, 0xc, 5, DestroyExoStringElem);
}
