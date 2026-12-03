// Function: je_game_00483830
// Address:  0x00483830 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:35:13.557Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483830
/*
 * Notes:
 * Purpose: NWScript virtual machine command handler (BioWare_GameLogic.cpp) that retrieves a 16-bit unsigned creature property from a scripted object target and pushes it back onto the VM integer stack. Struct offsets: global app manager pointer holds CVirtualMachine* at +0x9c and CGameObjectArray* at +0xa0; CGameObject exposes a virtual type-cast/accessor method (AsCreature) at vtable offset +0x18 (slot 6); the returned CGameCreature instance stores the queried uint16_t field at offset +0x4f8 (zero-extended via movzx to int32_t). ABI & codegen rationale: compiled as __stdcall with two unused 4-byte stack parameters (nCommandId, nParameters -> ret 0x8) and an 8-byte local frame holding objId (-0x8) and lookupId (-0x4). Caching m_pVirtualMachine in ebx and initializing result = 0 in edi prior to StackPopObject explains the early push edi / xor edi, edi before the underflow check, while sinking push esi into the post-pop path. Copying objId to lookupId and loading m_pObjectArray into a local pointer before invoking je_game_00461950 produces the exact pre-call scheduling and eax/edx allocation for the repeated virtual call pObject->AsCreature(). Edge cases: if StackPopObject (je_crt_00694ca0) fails, the handler immediately returns VM error -100 (0xffffff9c); if the object lookup returns NULL or AsCreature() returns NULL, the default value 0 is pushed; finally, StackPushInteger (je_crt_00694940) is converted branchlessly (neg/sbb/and/add) to return 0 on success or VM error -99 (0xffffff9d) on push failure.
 */

#include "je_common.h"

struct CGameCreature {
    uint8_t pad_000[0x4f8];
    uint16_t m_field4f8;
};

struct CGameObject {
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual CGameCreature* AsCreature();
};

struct CGameObjectArray {
    CGameObject* GetGameObject(uint32_t* objId);
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* outObjId);
    int32_t StackPushInteger(int32_t value);
};

struct CAppManager {
    uint8_t pad_000[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_00483830(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t result = 0;
    uint32_t objId;
    if (!pVM->StackPopObject(&objId)) {
        return -100;
    }
    uint32_t lookupId = objId;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObject = pArray->GetGameObject(&lookupId);
    if (pObject != 0 && pObject->AsCreature() != 0) {
        result = pObject->AsCreature()->m_field4f8;
    }
    return pVM->StackPushInteger(result) ? 0 : -99;
}
