// Function: je_crt_00459710
// Address:  0x00459710 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:35.590Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459710
/*
 * Notes:
 * Subsystem & Role:
 * Global handle registry insertion helper RegisterGameHandle. Guards against NULL handles before passing the address of the handle parameter to the global CGameHandleRegistry singleton at 0x0076C624 via AddHandle (0x004595B0).
 * 
 * Parameters & Key Offsets:
 * - pHandle ([esp+0x04]): void* handle pointer to register; ignored if NULL.
 * - g_gameHandleRegistry (0x0076C624): global CGameHandleRegistry singleton passed in ECX.
 * 
 * Algorithm & Side Effects:
 * 1. Tests pHandle against NULL; returns immediately (ret 0x4) if NULL.
 * 2. Passes &pHandle on the stack to g_gameHandleRegistry.AddHandle(&pHandle) and returns.
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 __stdcall null-checked registry wrapper cleanly with zero stack delta.
 */

class CGameHandleRegistry {
public:
    void AddHandle(void** ppHandle);
};

extern CGameHandleRegistry g_gameHandleRegistry;

void __stdcall RegisterGameHandle(void* pHandle) {
    if (pHandle != 0) {
        g_gameHandleRegistry.AddHandle(&pHandle);
    }
}
