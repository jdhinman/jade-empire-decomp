// Function: je_ai_00561680
// Address:  0x00561680 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:56.317Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00561680
/*
 * Notes:
 * Purpose: CWalkMesh::sub_00561680 (AI_Pathing_WalkMesh.cpp) resolves a pointer argument pTarget to its 1-based slot index (1..0x6c, i.e., 1..108) via an inlined FindIndex(void* pTarget) helper and tail-calls a sibling __thiscall method Helper(int idx) with that index (or 0 when pTarget is null or absent).
 * 
 * Struct Offsets: At offset 0x8c of CWalkMesh (this + 0x8c) sits void** m_pEntries, a pointer to a table of at least 0x6d (109) pointer-sized entries where index 0 is unused/sentinel and indices 1..0x6c are scanned linearly.
 * 
 * ABI & Codegen Rationale: Both sub_00561680 and Helper are __thiscall non-static member functions (this in ecx, 1 stack argument at [esp+0x4], callee cleans 4 bytes). Because sub_00561680 directly returns Helper(FindIndex(pTarget)), MSVC .NET 2003 (/O2 /Ob2) inlines FindIndex and converts the outer call into a sibling tail-call (mov [esp+0x4], eax; jmp <rel>) at every return path of FindIndex, staging the return value in eax (xor eax,eax for null; mov eax,esi after loop exit; mov esi,edx; mov eax,esi on match) before popping saved registers and preserving ecx. The loop condition i != 0x6d produces cmp edx, 0x6d; jne <rel> instead of jl, and strength reduction advances the array pointer by 4 per iteration.
 * 
 * Edge Cases: When pTarget is null, FindIndex returns 0 immediately without dereferencing m_pEntries. When pTarget is non-null, m_pEntries is assumed non-null with >= 109 entries; if no slot matches in [1, 108], 0 is forwarded to Helper.
 */

#include "je_common.h"

struct CWalkMesh {
    uint8_t pad_00[0x8c];
    void** m_pEntries;

    int Helper(int idx);
    int FindIndex(void* pTarget) {
        if (!pTarget) {
            return 0;
        }
        int nFound = 0;
        for (int i = 1; i != 0x6d; ++i) {
            if (m_pEntries[i] == pTarget) {
                nFound = i;
                break;
            }
        }
        return nFound;
    }
    int sub_00561680(void* pTarget);
};

int CWalkMesh::sub_00561680(void* pTarget) {
    return Helper(FindIndex(pTarget));
}
