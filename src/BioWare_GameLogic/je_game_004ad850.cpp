// Function: je_game_004ad850
// Address:  0x004ad850 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:03:22.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ad850
/*
 * Notes:
 * CArea::RemoveObjectFromTypeList(int nObjectType, uint32_t oidObject) is a 49-byte __thiscall forwarding method on CArea (callee cleans 2 stack arguments via ret 0x8) in BioWare_GameLogic.cpp.
 * 
 * Parameters & Layout:
 * - this (ECX): CArea instance whose packed 32-bit object handle m_idSelf resides at offset +0x8 (inherited from CGameObject).
 * - nObjectType ([esp+0x4]): object type discriminator (2..15) switched on by the callee to pick one of the per-type object lists stored at stride 0x18 inside CGameObjectManager.
 * - oidObject ([esp+0x8]): target object ID to operate on within the area's per-type object list.
 * - Global state: g_pAppManager (0x0076c924) holds CGameObjectManager* m_pObjectManager at +0xa0; g_nAreaIdMask (0x006e8340, value 0x07f80000) and g_nAreaIdShift (0x006e8344, value 0x13) extract the 8-bit area identifier from bits 19..26 of m_idSelf.
 * 
 * Algorithm & Side Effects:
 * The method fetches the CGameObjectManager reference via g_pAppManager->GetObjectManager(), extracts the unsigned area ID as (m_idSelf & g_nAreaIdMask) >> g_nAreaIdShift, and forwards (nAreaId, nObjectType, oidObject) to CGameObjectManager::RemoveObjectFromAreaTypeList (0x00460410), returning its result directly in EAX. The sibling method immediately preceding it at 0x004ad810 performs the same extraction for 0x00461200.
 * 
 * Codegen Notes:
 * Binding CGameObjectManager& rMgr = g_pAppManager->GetObjectManager() before the call causes MSVC 7.1 (/O2 /Oy) to load g_pAppManager->m_pObjectManager into EAX prior to pushing the arguments, constraining argument loads to EDX and emitting mov ecx, eax before call, matching all 14 instructions with zero stack frame.
 */

#include "je_common.h"

extern uint32_t g_nAreaIdMask;
extern uint32_t g_nAreaIdShift;

class CGameObjectManager {
public:
    void* RemoveObjectFromAreaTypeList(uint32_t nAreaId, int nObjectType, uint32_t oidObject);
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CGameObjectManager* m_pObjectManager;

    CGameObjectManager& GetObjectManager() {
        return *m_pObjectManager;
    }
};

extern CAppManager* g_pAppManager;

class CArea {
public:
    unsigned char m_pad00[0x8];
    uint32_t m_idSelf;

    void* RemoveObjectFromTypeList(int nObjectType, uint32_t oidObject);
};

void* CArea::RemoveObjectFromTypeList(int nObjectType, uint32_t oidObject) {
    CGameObjectManager& rMgr = g_pAppManager->GetObjectManager();
    return rMgr.RemoveObjectFromAreaTypeList((m_idSelf & g_nAreaIdMask) >> g_nAreaIdShift, nObjectType, oidObject);
}
