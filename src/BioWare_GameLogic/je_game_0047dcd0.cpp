// Function: je_game_0047dcd0
// Address:  0x0047dcd0 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:19:18.309Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047dcd0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetCreatureProperty implements an NWScript command handler in the Aurora/Odyssey virtual machine (BioWare_GameLogic.cpp / vmachinecommands.cpp) that pops a target object ID, resolves the creature object, queries an integer property, and pushes the result onto the VM stack.
 * 
 * Parameters & Layout:
 * - __thiscall handler taking (int32_t nCommandId, int32_t nParameters), cleaning 0x08 bytes on return.
 * - Allocates an SEH-guarded 12-byte local CExoStringEx (ctor 0x00653480, dtor 0x005a1a50) along with uint32_t oidTarget, temporary CObjectId, and CGameObject* pGameObject in a 0x18-byte stack frame.
 * - Accesses CVirtualMachine* (+0x9c) and CGameObjectArray* (+0xa0) on g_pAppManager via inline getters GetVirtualMachine() and GetObjectArray().
 * 
 * Algorithm & Edge Cases:
 * - Pops oidTarget via CVirtualMachine::StackPopObject (0x00694ca0); if the pop fails, sets nResult = -100 (0xffffff9c, stack underflow).
 * - Otherwise calls CGameObjectArray::GetGameObject(CObjectId(oidTarget), &pGameObject) (0x004610b0) and checks equality with g_nObjectArraySuccess (0x006e8470) and non-null pGameObject->AsNWSCreature() (vtable +0x3c).
 * - If valid, queries CNWSCreature::GetCreatureProperty() (0x004a90c0) and pushes it via StackPushInteger (0x00694b40), mapping nonzero -> 0 and zero -> -99 (0xffffff9d) via branchless neg/sbb/and/add; otherwise sets nResult = 0.
 * - Shares a single exit path destroying the local CExoStringEx and returning nResult.
 */

#include "je_common.h"

class CExoStringEx {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoStringEx();
    ~CExoStringEx();
};

struct CObjectId {
    uint32_t m_nId;
    CObjectId(uint32_t nId) : m_nId(nId) {}
};

class CNWSCreature {
public:
    int32_t GetCreatureProperty();
};

class CGameObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual CNWSCreature* AsNWSCreature();
};

class CGameObjectArray {
public:
    uint8_t GetGameObject(const CObjectId& rObjectId, CGameObject** ppGameObject);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pObjectId);
    int32_t StackPushInteger(int32_t nValue);
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameObjectArray* m_pObjectArray;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;
extern uint8_t g_nObjectArraySuccess;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandGetCreatureProperty(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandGetCreatureProperty(int32_t nCommandId, int32_t nParameters) {
    CExoStringEx sUnused;
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    uint32_t oidTarget;
    int32_t nResult;
    if (pVM->StackPopObject(&oidTarget)) {
        CGameObject* pGameObject;
        if (g_pAppManager->GetObjectArray()->GetGameObject(CObjectId(oidTarget), &pGameObject) == g_nObjectArraySuccess
            && pGameObject->AsNWSCreature() != 0) {
            nResult = pVM->StackPushInteger(pGameObject->AsNWSCreature()->GetCreatureProperty()) ? 0 : -99;
        } else {
            nResult = 0;
        }
    } else {
        nResult = -100;
    }
    return nResult;
}
