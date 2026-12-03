// Function: je_game_00481aa0
// Address:  0x00481aa0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:09.594Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481aa0
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler (BioWare_GameLogic.cpp, sub_00481aa0) that pops a target object ID and an integer query parameter from the script VM stack, resolves the game object, queries a component pointer at offset +0x620, and pushes the resulting integer back onto the VM stack.
 * 
 * Struct Offsets & Global Layout:
 * - g_pAppManager->m_pVirtualMachine (+0x9c): CVirtualMachine* used for StackPopObject (je_crt_00694ca0), StackPopInteger (je_crt_006948f0), and StackPushInteger (je_crt_00694940).
 * - g_pAppManager->m_pObjectManager (+0xa0): CObjectManager* retrieved via inline GetObjectManager() for object lookup (je_game_004611b0).
 * - CGameObject::m_pSubSystem (+0x620): pointer to a game-object sub-component exposing the integer query method (je_crt_00437fa0).
 * 
 * ABI & Codegen Rationale (MSVC .NET 2003 /O2 /Ob2 /Oy /GS /EHsc):
 * - Uses __thiscall member ABI with two unused 32-bit stack parameters (command ID and parameter count, ret 0x8) and a 12-byte local frame (nObjId at [esp+0x8], temporary CObjectId at [esp+0xc], nParam at [esp+0x10]).
 * - Declaring nResult before pVM yields the exact edi (pVM) / esi (nResult) register assignment; calling GetObjectManager()->GetObjectById(nObjId) with a 4-byte CObjectId wrapper passed by const reference reproduces the ecx/edx scheduling and stack temporary store before push edx.
 * - Storing pObj->m_pSubSystem in a local pointer before invoking QueryValue(nParam) preserves the mov eax, [eax+0x620] / push ecx / mov ecx, eax sequence.
 * 
 * Edge Cases & Return Codes:
 * - Returns -100 (0xffffff9c, VM stack underflow) if either StackPopObject or StackPopInteger fails.
 * - If GetObjectById returns null (invalid or destroyed object ID), the query is skipped and 0 is pushed as the default result.
 * - Returns 0 on success or -99 (0xffffff9d, VM stack overflow) if StackPushInteger fails, compiled branchlessly via neg/sbb/and 0x63/add -99.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjId);
    int32_t StackPopInteger(int32_t* pValue);
    int32_t StackPushInteger(int32_t nValue);
};

struct CSubSystem {
    int32_t QueryValue(int32_t nParam);
};

struct CGameObject {
    uint8_t m_pad0[0x620];
    CSubSystem* m_pSubSystem;
};

struct CObjectManager {
    CGameObject* GetObjectById(const CObjectId& rObjId);
};

struct CAppManager {
    uint8_t m_pad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CObjectManager* m_pObjectManager;

    inline CObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmdImplementer {
    int32_t sub_00481aa0(int32_t nCommandId, int32_t nParameters);
};

int32_t CVirtualMachineCmdImplementer::sub_00481aa0(int32_t nCommandId, int32_t nParameters) {
    int32_t nResult = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t nObjId;
    int32_t nParam;

    if (pVM->StackPopObject(&nObjId) && pVM->StackPopInteger(&nParam)) {
        CGameObject* pObj = g_pAppManager->GetObjectManager()->GetObjectById(nObjId);
        if (pObj != 0) {
            CSubSystem* pSub = pObj->m_pSubSystem;
            nResult = pSub->QueryValue(nParam);
        }
        return pVM->StackPushInteger(nResult) ? 0 : -99;
    }
    return -100;
}
