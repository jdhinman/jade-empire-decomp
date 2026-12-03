// Function: je_game_0047e530
// Address:  0x0047e530 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:47:00.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e530
/*
 * Notes:
 * NWScript virtual machine command handler (sub_0047e530) in BioWare_GameLogic.cpp. It retrieves the global VM pointer from g_pAppManager+0x9C, pops a 32-bit CObjectId handle via CVirtualMachine::StackPopObject (je_crt_00694ca0), resolves the object through g_pAppManager+0xA0 (CGameObjectArray::GetGameObject -> je_game_00461950), checks whether it is a creature via CGameObject vtable slot 31 (+0x7C, AsCreature), reads the 32-bit integer flag at CCreature+0xC4, and pushes the result with CVirtualMachine::StackPushInteger (je_crt_00694940).
 * 
 * ABI and codegen notes: Uses 8-byte callee-cleanup (ret 0x8) for two unused command-dispatch arguments (nCommandId, nParameters) and an 8-byte local stack frame. CObjectId has an explicit copy constructor, so passing it by value to inline GetGameObject(CObjectId) emits the copy store at [esp+0xc] prior to loading [eax+0xa0] under MSVC .NET 2003 /O2. AsCreature() is invoked twice (null check then field read) because MSVC cannot CSE across virtual calls. The callee-saved esi register is pushed lazily after the early-return path, and the final push-status check compiles branchlessly to neg/sbb/and 0x63/add -99.
 * 
 * Edge cases: Returns -100 (0xFFFFFF9C) if StackPopObject fails. Defaults the pushed integer to 1 when the object lookup returns null or AsCreature() returns null. Returns -99 (0xFFFFFF9D) if StackPushInteger fails, or 0 on success.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId() {}
    CObjectId(const CObjectId& other) : m_id(other.m_id) {}
};

struct CCreature {
    uint8_t pad_00[0xc4];
    int32_t m_nStateFlag;
};

struct CGameObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual CCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(CObjectId* pOutObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

struct CGameObjectArray {
    CGameObject* GetGameObjectById(const CObjectId* pObjectId);
    inline CGameObject* GetGameObject(CObjectId oid) {
        return GetGameObjectById(&oid);
    }
};

struct CAppManager {
    uint8_t pad_00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

int32_t __stdcall sub_0047e530(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int32_t nResult = 1;
    CObjectId oid;
    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }
    CGameObject* pObj = g_pAppManager->m_pObjectArray->GetGameObject(oid);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        nResult = pObj->AsCreature()->m_nStateFlag;
    }
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
