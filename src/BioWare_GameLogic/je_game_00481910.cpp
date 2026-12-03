// Function: je_game_00481910
// Address:  0x00481910 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:32:44.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481910
/*
 * Notes:
 * Function sub_00481910 (BioWare_GameLogic.cpp, 134 bytes, VA 0x00481910) is a BioWare Odyssey/Aurora NWScript virtual machine command handler using __stdcall (ret 0x8, 2 unused command dispatch arguments: command ID and argument count). Behavior: (1) Loads the VM pointer from g_pAppManager+0x9c (CVirtualMachine*) and pops a 32-bit object ID via je_crt_00694ca0 (StackPopObject). On pop failure (stack underflow), it returns -100 (0xFFFFFF9C) immediately without saving esi. (2) Converts the popped uint32_t into a 4-byte CObjectId temporary at [esp+0xc] and looks up the object in g_pAppManager+0xa0 (CGameObjectArray*) via inline GetGameObject -> je_game_00461950 (GetGameObjectPtr). (3) If the returned CGameObject* is non-null, invokes virtual slot 15 (vtable offset 0x3c, AsCreature()) twice: first to guard against non-creature objects, then again to dereference int32_t field at creature offset +0x500. Non-creature or invalid objects safely fall through with default result 0. (4) Pushes the resulting integer onto the VM stack via je_crt_00694940 (StackPushInteger) and returns 0 on success or -99 (0xFFFFFF9D, stack overflow) on failure via branchless neg/sbb/and 0x63/add -99. Codegen rationale: declaring CObjectId(uint32_t) passed by value to inline CGameObjectArray::GetGameObject(CObjectId) forces the stack copy into [esp+0xc] to schedule ahead of the m_pObjectArray dereference [eax+0xa0], yielding a 100% match under MSVC .NET 2003 /O2.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId(uint32_t id) : m_id(id) {}
};

struct CCreature {
    uint8_t pad_000[0x500];
    int32_t m_nValue;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual CCreature* AsCreature() = 0;
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameObjectArray {
    CGameObject* GetGameObjectPtr(const CObjectId& id);
    inline CGameObject* GetGameObject(CObjectId id) {
        return GetGameObjectPtr(id);
    }
};

struct CAppManager {
    uint8_t pad_000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_00481910(int32_t nCommandId, int32_t nNumArgs) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nResult = 0;
    uint32_t nObjectId;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    CGameObject* pObj = g_pAppManager->m_pObjectArray->GetGameObject(nObjectId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        nResult = pObj->AsCreature()->m_nValue;
    }
    return pVM->StackPushInteger(nResult) ? 0 : -99;
}
