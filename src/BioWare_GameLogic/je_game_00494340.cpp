// Function: je_game_00494340
// Address:  0x00494340 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:05:16.466Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00494340
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript virtual machine command handler in CNWVirtualMachineCommands (BioWare_GameLogic.cpp). Pops a target object ID and an integer boolean flag from the NWScript VM stack, resolves the target CGameObject, downcasts it via vtable slot 6 (offset +0x18), and sets or clears bit 0x20 in the entity's flags field at offset +0x04.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance.
 * - nCommandId, nParameters: Unused standard __thiscall VM command dispatch arguments (cleaned via ret 0x8).
 * - g_pAppManager->m_pVirtualMachine (+0x9C): CVirtualMachine* providing StackPopObject and StackPopInteger.
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* providing GetGameObject(const uint32_t&).
 * - CGameObject vtable +0x18 (slot 6): virtual CGameEntity* AsGameEntity().
 * - CGameEntity::m_nFlags (+0x04): uint32_t bitfield where bit 0x20 is toggled.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oidObject = 0xFFFFFFFF (OBJECT_INVALID) and pops an object ID via StackPopObject(&oidObject); returns -100 (VM stack underflow) on failure.
 * 2. Initializes bEnable = 0 and pops an integer via StackPopInteger(&bEnable); returns -100 on failure.
 * 3. Copies oidObject to a local reference argument and looks up pObject = GetGameObject(oidLookup).
 * 4. If pObject != NULL and pObject->AsGameEntity() != NULL, calls pObject->AsGameEntity()->SetFlagBit(bEnable), executing m_nFlags |= 0x20 when bEnable != 0 or m_nFlags &= ~0x20 when bEnable == 0.
 * 5. Returns 0 (success) regardless of whether the object existed.
 * 
 * Compiler Codegen Notes:
 * Inline GetAppManager/GetVirtualMachine/GetGameWorld getters plus inline CGameEntity::SetFlagBit(bEnable) reproduce the exact dual AsGameEntity() virtual calls, EDI load before the second vcall, and split epilogue across all 54 instructions.
 */

#include "je_common.h"

class CGameEntity {
public:
    unsigned char m_pad00[0x4];
    uint32_t m_nFlags;

    void SetFlagBit(int bEnable) {
        if (bEnable) {
            m_nFlags |= 0x20;
        } else {
            m_nFlags &= ~0x20;
        }
    }
};

class CGameObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual CGameEntity* AsGameEntity();
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPopInteger(int* pValue);
};

class CGameWorld {
public:
    CGameObject* GetGameObject(const uint32_t& oidObject);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorld* m_pGameWorld;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern CAppManager* g_pAppManager;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetEntityFlag(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetEntityFlag(int nCommandId, int nParameters) {
    uint32_t oidObject = 0xffffffff;
    if (!GetAppManager()->GetVirtualMachine()->StackPopObject(&oidObject)) {
        return -100;
    }

    int bEnable = 0;
    if (!GetAppManager()->GetVirtualMachine()->StackPopInteger(&bEnable)) {
        return -100;
    }

    uint32_t oidLookup = oidObject;
    CGameObject* pObject = GetAppManager()->GetGameWorld()->GetGameObject(oidLookup);
    if (pObject != 0 && pObject->AsGameEntity() != 0) {
        pObject->AsGameEntity()->SetFlagBit(bEnable);
    }

    return 0;
}
