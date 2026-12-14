// Function: je_game_0065fc10
// Address:  0x0065fc10 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:02:51.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065fc10
/*
 * Notes:
 * AcquireSyncHandle (0x0065fc10, 14 B) is a thin __cdecl wrapper around a Win32 __stdcall synchronization API imported via IAT slot 0x006e119c (e.g. EnterCriticalSection / Lock), dereferencing a pointer-to-handle and passing the underlying handle to the imported function.
 * 
 * Parameters & Calling Convention:
 * - ppHandle (void**, [esp+0x04]): pointer to a synchronization handle or CRITICAL_SECTION pointer.
 * - Returns int in eax from the __stdcall IAT target at 0x006e119c.
 * 
 * Behavior & Invariants:
 * 1. Loads the pointer ppHandle from [esp+0x04] and dereferences *ppHandle into ecx.
 * 2. Pushes *ppHandle and performs an indirect __stdcall through IAT slot 0x006e119c (callee cleans the 4-byte argument).
 * 3. Assumes ppHandle is non-null.
 * 
 * Compiler Codegen Notes:
 * Compiles to 5 instructions (mov eax,[esp+4]; mov ecx,[eax]; push ecx; call dword ptr [iat]; ret) in 14 bytes with zero stack frame.
 */

extern int (__stdcall *g_pfnLockHandle)(void* pHandle);

int AcquireSyncHandle(void** ppHandle) {
    return g_pfnLockHandle(*ppHandle);
}
