// Function: je_game_00483a70
// Address:  0x00483a70 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:09:38.247Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00483a70
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandCheckActionAvailable (0x00483A70, 307 bytes, BioWare_GameLogic.cpp) is a NWScript VM command handler that checks whether a target creature can perform a specified interaction/action mode on behalf of the calling script object, enforcing item requirements for mode 0 and flag bit 0x20 restrictions for mode 2.
 * 
 * Parameters & Key Offsets:
 * - this (CNWVirtualMachineCommands*, ecx -> esi): +0x08 uint32_t m_oidCaller (current script caller object ID).
 * - nCmdId (int32_t), nNumParams (int32_t): VM command dispatcher args (ret 0x8).
 * - g_pAppManager (0x0076C924): +0x9C CVirtualMachine* (StackPopObject 0x00694CA0, StackPopInteger 0x006948F0, StackPushInteger 0x00694940), +0xA0 CServerExoApp* (GetGameObject 0x00461950).
 * - CNWSObject: vtable +0x3C AsCreature(), +0x60 HasInventory(), +0x78 GetInventory() -> CInventory::HasItem (0x004E1D70).
 * - CNWSCreature: +0x04 uint8_t m_nFlags (bit 0x20 blocks mode 2), +0x438 m_nRequiredItemId, +0x46C m_bRequiresItem, CanPerformAction (0x004A8FE0).
 * 
 * Algorithm & Side Effects:
 * 1. Pops oidTarget and nMode from the VM stack, returning -100 if either pop fails.
 * 2. Resolves m_oidCaller and oidTarget via GetGameObject. If both exist and pTarget->AsCreature() is non-null, switches on nMode:
 *    - Case 0: if m_bRequiresItem is set, verifies pCaller->HasInventory() and pCaller->GetInventory()->HasItem(m_nRequiredItemId, 0) before calling CanPerformAction(nMode); otherwise calls CanPerformAction(0).
 *    - Case 2: calls CanPerformAction(2) only if !(m_nFlags & 0x20).
 *    - Default: calls CanPerformAction(nMode).
 * 3. Pushes nResult (0 on any failed guard) onto the VM stack, returning 0 on success or -99 on failure.
 * 
 * Codegen Details:
 * - Using nested if/else blocks for the two StackPop guards places the shared return -100 epilogue inline between the two pops, while leaving nResult uninitialized until each branch merges all zero paths into a single tail xor eax, eax without spilling ebp.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

struct CExoObjectId {
    uint32_t m_nId;
    CExoObjectId(uint32_t nId) : m_nId(nId) {}
};

class CInventory {
public:
    int32_t HasItem(int32_t nItemId, int32_t* pOutSlot);
};

class CNWSCreature {
public:
    unsigned char m_pad00[0x04];
    uint8_t m_nFlags;
    unsigned char m_pad05[0x433];
    int32_t m_nRequiredItemId;
    unsigned char m_pad43C[0x30];
    int32_t m_bRequiresItem;

    int32_t CanPerformAction(int32_t nMode);
};

class CNWSObject {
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
    virtual CNWSCreature* AsCreature();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual int32_t HasInventory();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual CInventory* GetInventory();
};

class CServerExoApp {
public:
    CNWSObject* GetGameObject(const CExoObjectId& rObjId);
};

class CVirtualMachine {
public:
    int32_t StackPopObject(uint32_t* pOut);
    int32_t StackPopInteger(int32_t* pOut);
    int32_t StackPushInteger(int32_t nVal);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pScriptVM;
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    uint32_t m_oidCaller;

    int32_t ExecuteCommandCheckActionAvailable(int32_t nCmdId, int32_t nNumParams);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandCheckActionAvailable(int32_t nCmdId, int32_t nNumParams) {
    uint32_t oidTarget;
    int32_t nMode;

    CVirtualMachine* pVM = g_pAppManager->m_pScriptVM;
    if (!pVM->StackPopObject(&oidTarget)) {
        return -100;
    } else {
        if (!pVM->StackPopInteger(&nMode)) {
            return -100;
        } else {
            CNWSObject* pCaller = g_pAppManager->GetServerExoApp()->GetGameObject(m_oidCaller);
            CNWSObject* pTarget = g_pAppManager->GetServerExoApp()->GetGameObject(oidTarget);

            int32_t nResult;
            if (pCaller && pTarget && pTarget->AsCreature()) {
                CNWSCreature* pCreature = pTarget->AsCreature();
                switch (nMode) {
                    case 0:
                        if (pCreature->m_bRequiresItem) {
                            if (pCaller->HasInventory()) {
                                int32_t nItemId = pCreature->m_nRequiredItemId;
                                if (pCaller->GetInventory()->HasItem(nItemId, 0)) {
                                    nResult = pCreature->CanPerformAction(nMode);
                                } else {
                                    nResult = 0;
                                }
                            } else {
                                nResult = 0;
                            }
                        } else {
                            nResult = pCreature->CanPerformAction(0);
                        }
                        break;
                    case 2:
                        if (!(pCreature->m_nFlags & 0x20)) {
                            nResult = pCreature->CanPerformAction(2);
                        } else {
                            nResult = 0;
                        }
                        break;
                    default:
                        nResult = pCreature->CanPerformAction(nMode);
                        break;
                }
            } else {
                nResult = 0;
            }

            return pVM->StackPushInteger(nResult) ? 0 : -99;
        }
    }
}
