// Function: je_game_00496fc0
// Address:  0x00496fc0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:35:57.868Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00496fc0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Creature Action Dispatch (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandResetCreature(int nCommandId, int nNumParams) implements an NWScript command that pops a target object ID from the VM stack, resolves the game object, verifies it is a creature via virtual cast, and invokes virtual method +0xac on the creature instance.
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*, +0xa0 holds CGameEngine* (CServerExoApp).
 * - CGameObject: vtable slot +0x34 (index 13) implements virtual CCreatureObject* AsCreature().
 * - CCreatureObject: vtable slot +0xac (index 43) implements the dispatched creature state reset/action method.
 * - nCommandId, nNumParams: standard NWScript command handler signature (unused).
 * 
 * Algorithm & Side Effects:
 * 1. Calls g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId) (0x694ca0); if the VM stack pop fails, returns -100 (VM error).
 * 2. Copies nObjectId into a lookup handle and resolves CGameObject* pObj via CGameEngine::GetGameObject(&nLookupId) (0x461950).
 * 3. If pObj is non-NULL and pObj->AsCreature() returns a non-NULL creature pointer, calls pObj->AsCreature()->ResetCreatureState() (vtable +0xac).
 * 4. Returns 0 (VM success).
 * 
 * Edge Cases & Modding Notes:
 * - Safely no-ops (returning 0) when passed OBJECT_INVALID or a non-creature object (placeable, trigger, door, area).
 * - Note that AsCreature() is invoked twice (once for the null check, once to dispatch +0xac) rather than cached in a local variable.
 * - Compiler codegen: using inline CAppManager::GetVirtualMachine() and GetGameEngine() getters matches MSVC 7.1's exact eax/ecx/edx register assignment across all 37 instructions.
 */

class CCreatureObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0; virtual void Pad30() = 0; virtual void Pad31() = 0;
    virtual void Pad32() = 0; virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual void Pad36() = 0; virtual void Pad37() = 0; virtual void Pad38() = 0; virtual void Pad39() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0;
    virtual void ResetCreatureState() = 0;
};

class CGameObject {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0;
    virtual CCreatureObject* AsCreature() = 0;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOutObjectId);
};

class CGameEngine {
public:
    CGameObject* GetGameObject(const unsigned long* pObjectId);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameEngine* m_pGameEngine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandResetCreature(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandResetCreature(int nCommandId, int nNumParams) {
    unsigned long nObjectId;
    if (!g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId)) {
        return -100;
    }

    unsigned long nLookupId = nObjectId;
    CGameObject* pObj = g_pAppManager->GetGameEngine()->GetGameObject(&nLookupId);
    if (pObj != 0 && pObj->AsCreature() != 0) {
        pObj->AsCreature()->ResetCreatureState();
    }
    return 0;
}
