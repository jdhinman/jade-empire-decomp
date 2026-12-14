// Function: je_crt_0050f050
// Address:  0x0050f050 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:33:20.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f050
/*
 * Notes:
 * Role & Subsystem:
 * Boolean status query function (IsSubSystemIdle) in the BioWare Aurora engine runtime subsystem (Engine_Runtime_CRT.cpp). Checks whether the global application's subsystem instance (at CExoApp + 0xa0) exists and currently has no pending items/operations.
 * 
 * Parameters & Struct Context:
 * - No parameters (free function reading global singleton pointer g_pExoApp at 0x76c924).
 * - CExoApp::m_pSubSystem (offset +0xa0): Pointer to the active CClientSubSystem instance (may be NULL during startup/shutdown).
 * - CClientSubSystem::m_nPendingCount (offset +0x1ec): Unsigned 32-bit counter tracking active or pending entries.
 * 
 * Algorithm & Side Effects:
 * Pure read-only query with no side effects. Dereferences g_pExoApp to fetch m_pSubSystem. If m_pSubSystem is non-null and its unsigned m_nPendingCount field at +0x1ec is <= 0 (i.e., zero), returns 1 in EAX. Otherwise, returns 0.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) loads g_pExoApp and m_pSubSystem into EAX, guards against NULL with test eax,eax / je, and tests the unsigned <= 0 condition via cmp DWORD PTR [eax+0x1ec],0 / ja (branching to xor eax,eax / ret when > 0, and falling through to mov eax,1 / ret when 0).
 */

struct CClientSubSystem {
    unsigned char m_pad00[0x1ec];
    unsigned int m_nPendingCount;
};

struct CExoApp {
    unsigned char m_pad00[0xa0];
    CClientSubSystem* m_pSubSystem;
};

extern CExoApp* g_pExoApp;

int IsSubSystemIdle() {
    CClientSubSystem* pSub = g_pExoApp->m_pSubSystem;
    if (pSub != 0 && pSub->m_nPendingCount <= 0) {
        return 1;
    }
    return 0;
}
