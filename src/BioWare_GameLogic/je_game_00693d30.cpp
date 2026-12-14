// Function: je_game_00693d30
// Address:  0x00693d30 (119 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:29:14.114Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693d30
/*
 * Notes:
 * Computes an entity's adjusted 3D position in CGameEntity::GetAdjustedPosition by querying its base position, adding a per-entry height/Y offset from the global world manager table, and subtracting 1.0f from the Z coordinate.
 * 
 * Parameters & Struct Layout:
 * - this (CGameEntity* in ECX): int m_nEntryKey at +0xf4, embedded CPathSubSystem m_cPathSubSystem at +0x118.
 * - Hidden sret return pointer (Vector3 by value, callee-clean ret 0x4).
 * - g_pWorldManager (global CWorldManager*): SNavigationEntry* m_pEntries at +0x20dbc.
 * - SNavigationEntry (size 0x84 bytes, 33 dwords): float m_fHeightOffset at +0x10.
 * 
 * Algorithm & Side Effects:
 * - Calls m_cPathSubSystem.FindEntryIndex(m_nEntryKey, 1) to resolve the entry index in the world manager's navigation/layout table.
 * - Calls GetBasePosition() to obtain the entity's current Vector3 position.
 * - Adds g_pWorldManager->m_pEntries[nIndex].m_fHeightOffset to vPos.y and subtracts 1.0f from vPos.z, then returns the modified Vector3 by value.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 multiplies nIndex by sizeof(SNavigationEntry) = 0x84 using shl edx, 5; add edx, edi; [ecx+edx*4+0x10], interleaves the x87 fadd/fsub operations with copying x/y/z into the caller's hidden return buffer, and returns via ret 0x4.
 */

#include "je_common.h"

struct SNavigationEntry {
    unsigned char m_pad00[0x10];
    float m_fHeightOffset;
    unsigned char m_pad14[0x70];
};

struct CWorldManager {
    unsigned char m_pad00[0x20dbc];
    SNavigationEntry* m_pEntries;
};

extern CWorldManager* g_pWorldManager;

struct CPathSubSystem {
    int FindEntryIndex(int nKey, int bFlag);
};

class CGameEntity {
public:
    unsigned char m_pad00[0xf4];
    int m_nEntryKey;
    unsigned char m_padF8[0x20];
    CPathSubSystem m_cPathSubSystem;

    Vector3 GetBasePosition();
    Vector3 GetAdjustedPosition();
};

Vector3 CGameEntity::GetAdjustedPosition() {
    int nIndex = m_cPathSubSystem.FindEntryIndex(m_nEntryKey, 1);
    Vector3 vPos = GetBasePosition();
    vPos.y += g_pWorldManager->m_pEntries[nIndex].m_fHeightOffset;
    vPos.z -= 1.0f;
    return vPos;
}
