// Function: je_crt_006e0850
// Address:  0x006e0850 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:10:57.964Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0850
/*
 * Notes:
 * DestroyStaticPoolEntries is a CRT atexit destructor thunk that tears down a global fixed-size array of 5,000 12-byte objects at process exit by invoking the CRT exception-safe vector destructor helper (__ehvec_dtor).
 * 
 * Subsystem & Parameters:
 * - Part of the CRT static teardown subsystem (__cdecl, takes no parameters, returns void).
 * - Registered with atexit() during static initialization to run during process shutdown.
 * 
 * Key Globals & Call Targets:
 * - Global array base address: 0x79E910 (5,000 elements of 0x0C bytes each, 60,000 bytes total).
 * - Per-element destructor: 0x5A1A50 (__thiscall).
 * - CRT vector destructor helper: 0x6B2816 (__stdcall, takes pArray, elementSize=0x0C, count=0x1388, pfnDtor).
 * 
 * Algorithm & Side Effects:
 * - Pushes the four arguments right-to-left (pfnDtor, 5000, 12, g_aStaticPoolEntries) and calls the __stdcall vector destructor helper, which invokes the destructor on each element in reverse order with EH unwind safety.
 * 
 * Compiler Codegen Notes:
 * - Declaring the CRT vector destructor helper as __stdcall emits the exact 6-instruction sequence (four pushes, call, ret) with no caller stack cleanup under MSVC 7.1 (/O2).
 */

typedef void (__cdecl *DestructorFn)(void);

extern "C" void __stdcall DestroyObjectArray(void* pArray, unsigned int nElementSize, int nCount, DestructorFn pfnDtor);

struct SStaticPoolEntry {
    int m_anData[3];
};

extern SStaticPoolEntry g_aStaticPoolEntries[5000];
extern void __cdecl DestroyPoolEntry();

void __cdecl DestroyStaticPoolEntries()
{
    DestroyObjectArray(g_aStaticPoolEntries, sizeof(SStaticPoolEntry), 5000, DestroyPoolEntry);
}
