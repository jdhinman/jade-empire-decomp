// Function: je_game_004893a0
// Address:  0x004893a0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:58:52.863Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004893a0
/*
 * Notes:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (VA 0x004893a0, 134 bytes, __thiscall on CVirtualMachineCommands taking two unused 32-bit command dispatch parameters nCommandId and nNumParams with callee cleanup ret 0x8). Behavior: retrieves the active CVirtualMachine pointer from the global CAppManager singleton at offset +0x9c and pops two script stack arguments in sequence: an object identifier via je_crt_00694ca0 (StackPopObject) and a 32-bit integer value via je_crt_006948f0 (StackPopInteger). If either stack pop fails (returns 0), the handler immediately aborts and returns -100 (0xFFFFFF9C, the BioWare Aurora/Odyssey VM stack underflow error code). Otherwise, it copies the popped object ID into a local lookup variable, reads the CGameObjectArray manager from CAppManager+0xa0, and resolves the object pointer through je_game_00461950 (GetObjectByIdPtr). If the resolved CGameObject* is non-null and its virtual downcast check at vtable offset +0x7c (slot 31, AsCreature) returns a non-null CGameCreature*, it invokes the same virtual downcast a second time and writes the popped 32-bit integer into CGameCreature+0x108 via an inline setter. ABI and codegen notes: declaring nValue, nLookupId, and nObjectId in reverse stack-slot order reproduces the exact 12-byte local frame ([esp+0x4] object ID, [esp+0x8] lookup copy, [esp+0xc] value); separating the two pop failure checks keeps the shared -100 return epilogue inline at instruction 17; binding pArray after copying nLookupId schedules ecx for the singleton dereference and edx for the lookup pointer; and writing field +0x108 through an inline setter causes MSVC 2003 to preload the escaped nValue local into callee-saved edi prior to the second vtable+0x7c call. Edge cases: invalid or destroyed object IDs and non-creature objects silently no-op and return 0 (success), matching standard BioWare NWScript setter semantics.
 */

#include "je_common.h"

struct CGameCreature {
    uint8_t m_pad[0x108];
    int32_t m_nField108;
    void SetField108(int32_t nVal) { m_nField108 = nVal; }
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
    virtual CGameCreature* AsCreature();
};

struct CVirtualMachine {
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPopInteger(int32_t* pValue);
};

struct CGameObjectArray {
    CGameObject* GetObjectByIdPtr(const uint32_t* pObjectId);
};

struct CAppManager {
    uint8_t m_pad[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int32_t sub_004893a0(int32_t nCommandId, int32_t nNumParams);
};

int32_t CVirtualMachineCommands::sub_004893a0(int32_t nCommandId, int32_t nNumParams) {
    (void)nCommandId;
    (void)nNumParams;
    int32_t nValue;
    uint32_t nLookupId;
    uint32_t nObjectId;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&nObjectId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    nLookupId = nObjectId;
    CGameObjectArray* pArray = g_pAppManager->m_pObjectArray;
    CGameObject* pObj = pArray->GetObjectByIdPtr(&nLookupId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->SetField108(nValue);
    }
    return 0;
}
