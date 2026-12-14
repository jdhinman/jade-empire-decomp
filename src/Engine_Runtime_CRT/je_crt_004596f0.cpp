// Function: je_crt_004596f0
// Address:  0x004596f0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:34.420Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004596f0
/*
 * Notes:
 * Subsystem & Role:
 * Global handle registry removal helper UnregisterGameHandle. Guards against NULL handles before passing the address of the handle parameter to the global CGameHandleRegistry singleton at 0x0076C624 via RemoveHandle (0x004064A0).
 * 
 * Parameters & Key Offsets:
 * - pHandle ([esp+0x04]): void* handle pointer to unregister; ignored if NULL.
 * - g_gameHandleRegistry (0x0076C624): global CGameHandleRegistry singleton passed in ECX.
 * 
 * Algorithm & Side Effects:
 * 1. Checks if pHandle == NULL; returns immediately (ret 0x4) if so.
 * 2. Takes the address of the stack parameter (&pHandle), loads &g_gameHandleRegistry into ECX, and calls RemoveHandle(&pHandle).
 * 
 * Compiler Codegen Notes:
 * Using __stdcall with &pHandle matches the exact 7-instruction zero-frame sequence (cmp [esp+4], 0; je; lea eax, [esp+4]; push eax; mov ecx, addr; call; ret 4).
 */

class CGameHandleRegistry {
public:
    void RemoveHandle(void** ppHandle);
};

extern CGameHandleRegistry g_gameHandleRegistry;

void __stdcall UnregisterGameHandle(void* pHandle) {
    if (pHandle != 0) {
        g_gameHandleRegistry.RemoveHandle(&pHandle);
    }
}
