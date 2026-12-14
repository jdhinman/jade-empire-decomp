// Function: je_game_0049afd0
// Address:  0x0049afd0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:18.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049afd0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureStatValue implements an NWScript command that pops an object ID from the VM stack, resolves the object to a creature, reads the primary integer field from its stat block subobject, and pushes the result onto the VM stack.
 * 
 * Subsystem & Parameters:
 * - Part of the NWScript VM command implementer subsystem (CVirtualMachineCmdImplementer, __thiscall, cleans 8 bytes via ret 0x8).
 * - Takes int nCommandId and int nParameters; returns 0 on success, -100 (0xFFFFFF9C) on StackPopObject failure, or -99 (0xFFFFFF9D) on StackPushInteger failure.
 * 
 * Key Struct Layout & Offsets:
 * - Global g_pAppManager (+0x9C -> CVirtualMachine*, +0xA0 -> CClientExoApp*).
 * - CGameObject vtable slot +0x24 (AsCreature) returns CGameCreature* or null.
 * - CGameCreature::m_pStatBlock at +0x1B8 points to a CCreatureStatBlock whose primary integer value resides at +0x00.
 * 
 * Algorithm & Side Effects:
 * - Initializes nReturnCode = 0, nResult = 0, and nObjectId = 0xFFFFFFFF (OBJECT_INVALID).
 * - Pops nObjectId via StackPopObject; on failure records nReturnCode = -100.
 * - On success resolves the object via GetGameObject(CGameObjectId(nObjectId)), checks pObject, pObject->AsCreature(), and pObject->AsCreature()->m_pStatBlock, and reads m_nPrimaryValue into nResult.
 * - Always pushes nResult via StackPushInteger; if that push fails returns -99, otherwise returns nReturnCode.
 * 
 * Compiler Codegen Notes:
 * - Accessing CVirtualMachine and CClientExoApp via inline getters on CAppManager reproduces MSVC 7.1's exact eax/ecx/edx scratch allocation order and stack temporary placement for CGameObjectId across all 54 instructions.
 */

struct CGameObjectId {
    unsigned int m_nId;
    CGameObjectId(unsigned int nId) : m_nId(nId) {}
};

struct CCreatureStatBlock {
    int m_nPrimaryValue;
};

class CGameCreature {
public:
    unsigned char m_pad00[0x1B8];
    CCreatureStatBlock* m_pStatBlock;
};

class CGameObject {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0C();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1C();
    virtual void Pad20();
    virtual CGameCreature* AsCreature();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* pObjectId);
    int StackPushInteger(int nValue);
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(const CGameObjectId& id);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    int ExecuteCommandGetCreatureStatValue(int nCommandId, int nParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureStatValue(int nCommandId, int nParameters)
{
    int nReturnCode = 0;
    int nResult = 0;
    unsigned int nObjectId = 0xFFFFFFFF;

    if (g_pAppManager->GetVirtualMachine()->StackPopObject(&nObjectId))
    {
        CGameObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(CGameObjectId(nObjectId));
        if (pObject != 0 && pObject->AsCreature() != 0 && pObject->AsCreature()->m_pStatBlock != 0)
        {
            nResult = pObject->AsCreature()->m_pStatBlock->m_nPrimaryValue;
        }
    }
    else
    {
        nReturnCode = -100;
    }

    if (!g_pAppManager->m_pVirtualMachine->StackPushInteger(nResult))
    {
        return -99;
    }
    return nReturnCode;
}
