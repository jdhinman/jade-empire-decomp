// Function: je_game_00485200
// Address:  0x00485200 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:47:19.554Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00485200
/*
 * Notes:
 * Role and Subsystem:
 * CGameActionNode::ExecuteAction (BioWare_GameLogic.cpp, VA 0x00485200) resolves an object identifier stored on the action node through the global application manager's object table, extracts an associated target handle, and invokes a subsystem release/lookup operation, returning a standard Aurora action status code (0 on success, -99 on failure).
 * 
 * Parameters and Key Layout:
 * - this (ECX): CGameActionNode* with unsigned int m_nObjectId at offset +0x08.
 * - nParam1 ([esp+4]), nParam2 ([esp+8]): two unused 32-bit stack arguments conforming to a virtual action callback signature (callee-cleaned via ret 8).
 * - Global g_pAppManager (0x0076c924): application manager singleton pointer.
 *   - +0x9c: CGameSubsystem* m_pSubsystem (invokes 0x00694cf0).
 *   - +0xa0: CGameObjectTable* m_pObjectTable (invokes 0x00461950).
 * - Global g_nInvalidObjectId (0x006e832c, .rdata constant 0xffffffff): sentinel ID used when the lookup fails.
 * - CGameObjectEntry: contains unsigned int m_nTargetId at offset +0x2c.
 * 
 * Algorithm and Side Effects:
 * 1. Copies m_nObjectId (+0x08) to a local stack variable nLocalId and caches g_pAppManager->m_pObjectTable (+0xa0).
 * 2. Initializes nTargetId to g_nInvalidObjectId (0xffffffff) and calls CGameObjectTable::FindById(&nLocalId) (0x00461950).
 * 3. If FindById returns a non-NULL entry, updates nTargetId from pEntry->m_nTargetId (+0x2c).
 * 4. Calls g_pAppManager->m_pSubsystem->ReleaseById(nTargetId) (0x00694cf0) and maps non-zero return values to 0 and zero return values to -99 (0xffffff9d).
 * 
 * Edge Cases and Invariants:
 * When FindById returns NULL, ReleaseById is still invoked with the invalid sentinel ID (0xffffffff), relying on 0x00694cf0 to reject the sentinel and return 0, which this method translates to -99.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): allocates the 4-byte local nLocalId via push ecx / pop ecx, caches m_pObjectTable into a local pointer so ECX/EDX scratch allocation matches the original binary's mov ecx, [g_pAppManager] / lea edx, [esp+4] phase, and compiles the ternary ? 0 : -99 branchlessly into neg eax; sbb eax, eax; and eax, 0x63; add eax, 0xffffff9d.
 */

#include "je_common.h"

struct CGameObjectEntry {
    unsigned char m_pad00[0x2c];
    unsigned int m_nTargetId;
};

class CGameObjectTable {
public:
    CGameObjectEntry* FindById(unsigned int* pObjectId);
};

class CGameSubsystem {
public:
    int ReleaseById(unsigned int nTargetId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CGameSubsystem* m_pSubsystem;
    CGameObjectTable* m_pObjectTable;
};

extern CAppManager* g_pAppManager;
extern const unsigned int g_nInvalidObjectId;

class CGameActionNode {
public:
    unsigned char m_pad00[0x08];
    unsigned int m_nObjectId;

    int ExecuteAction(int nParam1, int nParam2);
};

int CGameActionNode::ExecuteAction(int nParam1, int nParam2) {
    unsigned int nLocalId = m_nObjectId;
    CGameObjectTable* pTable = g_pAppManager->m_pObjectTable;
    unsigned int nTargetId = g_nInvalidObjectId;
    CGameObjectEntry* pEntry = pTable->FindById(&nLocalId);
    if (pEntry != 0) {
        nTargetId = pEntry->m_nTargetId;
    }
    return g_pAppManager->m_pSubsystem->ReleaseById(nTargetId) ? 0 : -99;
}
