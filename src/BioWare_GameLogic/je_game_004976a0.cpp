// Function: je_game_004976a0
// Address:  0x004976a0 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:31:20.154Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004976a0
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript/Odyssey VM command handler (VA 0x004976A0, 142 bytes, __thiscall taking 2 unused int32_t stack arguments commandId and numParams, ret 0x8). Pops a 32-bit object ID (initialized to 0xFFFFFFFF / OBJECT_INVALID) from the VM stack via g_pAppManager->GetVM() (offset +0x9C) calling je_crt_00694ca0. On pop failure, returns -100 (0xFFFFFF9C, VM stack underflow error). On success, resolves the object through g_pAppManager->GetObjectManager() (offset +0xA0) calling je_game_00461950 with a const int32_t& temporary copy at [esp+0xC]. If the returned GameObject* is non-null, invokes virtual slot +0x24 (index 9, AsCreature()) to verify the object is a creature, checks its sub-controller pointer at CreatureObject+0x1B8 against null, and calls je_crt_004fcdb0 on that sub-controller before returning 0. Keeping result=0 in EDI across the branch produces the exact shrink-wrapped push esi, cmp [eax+0x1b8], edi, and dual epilogue layout; inline GetVM()/GetObjectManager() accessors produce the exact EAX/EDX register allocation sequence throughout.
 */

#include "je_common.h"

struct SubController {
    void Reset();
};

struct CreatureObject {
    uint8_t pad_00[0x1b8];
    SubController* m_pSub;
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual CreatureObject* AsCreature();
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t* pOid);
};

struct ObjectManager {
    GameObject* Lookup(const int32_t& oid);
};

struct AppManager {
    uint8_t pad_00[0x9c];
    VirtualMachine* m_pVM;
    ObjectManager* m_pObjectManager;

    VirtualMachine* GetVM() { return m_pVM; }
    ObjectManager* GetObjectManager() { return m_pObjectManager; }
};

extern AppManager* g_pAppManager;

struct VirtualMachineCommands {
    int32_t sub_004976a0(int32_t commandId, int32_t numParams);
};

int32_t VirtualMachineCommands::sub_004976a0(int32_t commandId, int32_t numParams) {
    uint32_t oid = 0xffffffff;
    int32_t result = 0;
    if (g_pAppManager->GetVM()->StackPopObject(&oid)) {
        GameObject* obj = g_pAppManager->GetObjectManager()->Lookup(oid);
        if (obj != 0 && obj->AsCreature() != 0 && obj->AsCreature()->m_pSub != 0) {
            obj->AsCreature()->m_pSub->Reset();
        }
    } else {
        result = -100;
    }
    return result;
}
