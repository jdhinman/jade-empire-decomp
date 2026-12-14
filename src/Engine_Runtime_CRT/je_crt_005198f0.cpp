// Function: je_crt_005198f0
// Address:  0x005198f0 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:12:41.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005198f0
/*
 * Notes:
 * RegisterGuiObject registers a CGuiObject instance with the global CGuiManager table, lazily allocating a unique 32-bit object identifier if the object does not already carry one (callee-clean 1-argument function, ret 0x4).
 * 
 * Parameters:
 * - pObject ([esp+0x4]): Pointer to the CGuiObject to register (must be non-null; dereferenced unconditionally at +0x1C).
 * 
 * Key struct layout & globals:
 * - CGuiObject+0x1C: m_nObjectId (uint32_t, 0 indicates an unassigned ID).
 * - g_nNextGuiObjectId (data segment counter initialized to 7): Monotonically increasing ID generator for dynamically registered objects.
 * - g_pGuiManager (global singleton pointer): Manager owning the registration table; exposes __thiscall RegisterObject(CGuiObject* pObject, uint32_t nObjectId).
 * 
 * Algorithm & side effects:
 * Reads pObject->m_nObjectId into a local. If the ID is 0, fetches the current g_nNextGuiObjectId and post-increments the global counter (note that pObject->m_nObjectId itself is not written back here; RegisterObject receives the chosen ID directly). Finally invokes g_pGuiManager->RegisterObject(pObject, nObjectId).
 * 
 * Compiler codegen notes:
 * With /O2 /Oy /G7 under MSVC 7.1, the post-increment lowers to `mov ecx, ds:<addr>; mov eax, ecx; add ecx, 1; mov ds:<addr>, ecx` (avoiding `inc` for Pentium 4 partial-flag stall avoidance) and keeps pObject in EDX across the branch with zero stack frame overhead (13 instructions, 44 bytes).
 */

#include "je_common.h"

struct CGuiObject {
    uint8_t m_pad00[0x1C];
    uint32_t m_nObjectId; // +0x1C
};

class CGuiManager {
public:
    void RegisterObject(CGuiObject* pObject, uint32_t nObjectId);
};

extern uint32_t g_nNextGuiObjectId;
extern CGuiManager* g_pGuiManager;

void __stdcall RegisterGuiObject(CGuiObject* pObject) {
    uint32_t nObjectId = pObject->m_nObjectId;
    if (nObjectId == 0) {
        nObjectId = g_nNextGuiObjectId++;
    }
    g_pGuiManager->RegisterObject(pObject, nObjectId);
}
