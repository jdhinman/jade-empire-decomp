// Function: je_game_00481e10
// Address:  0x00481e10 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:31:15.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481e10
/*
 * Notes:
 * BioWare_GameLogic.cpp NWScript virtual machine command handler (VA 0x00481E10, 134 bytes, __thiscall with 2 unused stack arguments nCommandId and nParameters, ret 0x8, 12-byte local frame). Pops a target object ID (`je_crt_00694ca0`) and a 32-bit integer value (`je_crt_006948f0`) from the script VM stack at `[g_pAppManager+0x9C]`. If either stack pop returns zero, both branches jump to the trailing error epilogue returning `-100` (`0xFFFFFF9C`, VM stack pop failure). Otherwise, it copies the popped object ID into a local lookup variable (`[esp+0x8]`), loads the object manager from `[g_pAppManager+0xA0]`, and resolves the target `GameObject*` via `je_game_00461950(&lookupId)`. When the resolved object is non-null and its virtual downcast `AsCreature()` at vtable slot 6 (`+0x18`) returns non-null, it invokes `AsCreature()` a second time and writes the popped integer to `CreatureObject+0x708` via an inline setter `SetField708(int32_t)`. Using an inline setter causes MSVC 2003 `/O2` to evaluate the argument `nValue` into callee-saved `edi` (with shrink-wrapped `push edi`/`pop edi`) prior to the second `AsCreature()` virtual call. Edge cases: invalid object IDs or non-creature objects are silently ignored and still return `0` (success), whereas VM stack underflow on either parameter aborts early with `-100`.
 */

#include "je_common.h"

struct CreatureObject {
    uint8_t pad000[0x708];
    int32_t m_nField708;
    void SetField708(int32_t nValue) { m_nField708 = nValue; }
};

struct GameObject {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual CreatureObject *AsCreature();
};

struct VirtualMachine {
    int32_t StackPopObject(uint32_t *pObjectId);
    int32_t StackPopInteger(int32_t *pValue);
};

struct ObjectManager {
    GameObject *GetGameObject(const uint32_t *pObjectId);
};

struct AppManager {
    uint8_t pad00[0x9c];
    VirtualMachine *m_pVirtualMachine;
    ObjectManager *m_pObjectManager;
};

extern AppManager *g_pAppManager;

struct VirtualMachineCommands {
    int32_t sub_00481e10(int32_t nCommandId, int32_t nParameters);
};

int32_t VirtualMachineCommands::sub_00481e10(int32_t nCommandId, int32_t nParameters) {
    uint32_t oidTarget;
    int32_t nValue;
    VirtualMachine *pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopObject(&oidTarget) || !pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    uint32_t lookupId = oidTarget;
    ObjectManager *pObjectManager = g_pAppManager->m_pObjectManager;
    GameObject *pObject = pObjectManager->GetGameObject(&lookupId);
    if (pObject != 0 && pObject->AsCreature() != 0) {
        pObject->AsCreature()->SetField708(nValue);
    }
    return 0;
}
