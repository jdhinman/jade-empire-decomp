// Function: je_game_0041bbd0
// Address:  0x0041bbd0 (176 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:19.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041bbd0
/*
 * Notes:
 * Role & Subsystem: Default constructor for a BioWare Aurora game-logic state container (modeled here as CPartyTargetState) in BioWare_GameLogic.cpp, invoked by its sibling initialization routine at 0x0041bc80.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this pointer in ECX, returns this in EAX, 0 stack arguments).
 * - +0x00 (4 B): m_idPrimary (CGameObjectId) — primary object identifier handle.
 * - +0x04..+0x1C (28 B): m_aSecondaryIds[7] (CGameObjectId[7]) — fixed-size array of seven secondary object identifier handles.
 * - +0x20 (4 B): m_aPendingIds.m_pElements — dynamic array backing pointer.
 * - +0x24 (4 B): m_aPendingIds.m_nCount — active element count.
 * - +0x28 (4 B): m_aPendingIds.m_nCapacity — allocated element capacity.
 * 
 * Algorithm & Side Effects:
 * 1. Implicit member construction initializes m_idPrimary and each of the seven m_aSecondaryIds elements from the default invalid object ID global (0x006e832c, value 0xFFFFFFFF).
 * 2. The constructor body then explicitly resets m_idPrimary and all seven elements of m_aSecondaryIds to the runtime invalid object ID global (0x0075b394, value 0xFFFFFFFF).
 * 3. Finally, the trailing CExoArrayList-compatible array header is zero-initialized in the order m_nCount (+0x24), m_nCapacity (+0x28), m_pElements (+0x20).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - No branches, calls, or exception-handling frames are emitted; only ESI is preserved across the function.
 * - MSVC 7.1 (/O2) fully unrolls both the 7-element CGameObjectId default-constructor array loop (leaving a harmless dead add ecx, 4 after the final store) and the subsequent 7-iteration invalid-ID assignment loop, reloading the external globals on each iteration because they are non-const extern storage.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectIdDefault;
extern uint32_t g_nInvalidObjectId;

struct CGameObjectId {
    uint32_t m_nId;
    CGameObjectId() {
        m_nId = g_nInvalidObjectIdDefault;
    }
};

struct CExoArrayListBase {
    uint32_t* m_pElements;
    int m_nCount;
    int m_nCapacity;
};

class CPartyTargetState {
public:
    CGameObjectId m_idPrimary;
    CGameObjectId m_aSecondaryIds[7];
    CExoArrayListBase m_aPendingIds;

    CPartyTargetState();
};

CPartyTargetState::CPartyTargetState() {
    m_idPrimary.m_nId = g_nInvalidObjectId;
    for (int i = 0; i < 7; ++i) {
        m_aSecondaryIds[i].m_nId = g_nInvalidObjectId;
    }
    m_aPendingIds.m_nCount = 0;
    m_aPendingIds.m_nCapacity = 0;
    m_aPendingIds.m_pElements = 0;
}
