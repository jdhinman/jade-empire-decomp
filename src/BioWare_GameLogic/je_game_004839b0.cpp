// Function: je_game_004839b0
// Address:  0x004839b0 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:13:59.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004839b0
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript virtual machine command handler CNWVirtualMachineCommands::ExecuteCommandGetIsDead in BioWare_GameLogic.cpp. Pops a target object ID from the NWScript VM stack, checks whether the resolved object is dead (testing creature states 9 and 8 for creatures, or delegating to virtual GetIsDead for non-creature objects), and pushes the resulting integer boolean (1 = dead / invalid object, 0 = alive) onto the VM stack.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance.
 * - nCommandId, nParameters: Unused standard __thiscall VM command dispatch arguments (cleaned via ret 0x8).
 * - g_pAppManager->m_pVirtualMachine (+0x9C): CVirtualMachine* providing StackPopObject (0x00694CA0) and StackPushInteger (0x00694940).
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* providing GetGameObject(const uint32_t&) (0x00461950).
 * - CGameObject vtable +0x18 (slot 6): virtual CGameCreature* AsCreature().
 * - CGameObject vtable +0xA4 (slot 41): virtual int GetIsDead().
 * - CGameCreature::HasState (0x004B81F0): queries creature state IDs 9 and 8 (dead/dying states).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bIsDead = 1 and pops oidObject via StackPopObject(&oidObject); returns -100 (VM stack underflow) on failure.
 * 2. Resolves pObject = GetGameObject(oidLookup). If NULL, leaves bIsDead = 1 (invalid objects are treated as dead).
 * 3. If pObject->AsCreature() is non-null, checks HasState(9) || HasState(8) on the creature to set bIsDead to 1 or 0; otherwise calls virtual pObject->GetIsDead().
 * 4. Pushes bIsDead via StackPushInteger and returns 0 on success or -99 (VM stack overflow) on failure.
 * 
 * Compiler Codegen Notes:
 * Inline GetAppManager/GetVirtualMachine/GetGameWorld accessors and explicit if/else assignment of bIsDead reproduce the exact dual AsCreature() virtual calls and branchless neg/sbb/and/add return across all 66 instructions.
 */

class CGameCreature {
public:
    int HasState(int nState);
};

class CGameObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual CGameCreature* AsCreature();
    virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18();
    virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22();
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38();
    virtual void V39(); virtual void V40();
    virtual int GetIsDead();
};

class CVirtualMachine {
public:
    int StackPopObject(uint32_t* pObjectId);
    int StackPushInteger(int nValue);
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
    int ExecuteCommandGetIsDead(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetIsDead(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = GetAppManager()->GetVirtualMachine();
    uint32_t oidObject;
    int bIsDead = 1;

    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }

    uint32_t oidLookup = oidObject;
    CGameObject* pObject = GetAppManager()->GetGameWorld()->GetGameObject(oidLookup);
    if (pObject != 0) {
        if (pObject->AsCreature() != 0) {
            CGameCreature* pCreature = pObject->AsCreature();
            if (pCreature->HasState(9) || pCreature->HasState(8)) {
                bIsDead = 1;
            } else {
                bIsDead = 0;
            }
        } else {
            bIsDead = pObject->GetIsDead();
        }
    }

    return pVM->StackPushInteger(bIsDead) ? 0 : -99;
}
