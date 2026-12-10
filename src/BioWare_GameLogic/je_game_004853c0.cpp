// Function: je_game_004853c0
// Address:  0x004853c0 (100 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:08:04.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004853c0
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureProperty (BioWare_GameLogic.cpp, 0x004853c0, 100 bytes) implements a zero-argument NWScript VM command that reads an integer property (+0x5C) from the executing creature object and pushes it onto the script stack.
 * 
 * Parameters (thiscall, ret 0x8):
 * - nCommandId (int), nNumParameters (int): Standard VM command dispatcher arguments (unused here).
 * 
 * Key struct layout and globals:
 * - g_pAppManager (+0x9C m_pVirtualMachine, +0xA0 m_pClient).
 * - CVirtualMachineCmdImplementer::m_oidObjectSelf (+0x08): Object ID of OBJECT_SELF.
 * - CGameObject vtable slot 31 (+0x7C): AsCreature() returning CCreatureObject* or null.
 * - CCreatureObject::m_nCreatureField (+0x5C): Integer property returned by the script command.
 * 
 * Algorithm and side effects:
 * 1. Defaults nResult to -1 and resolves OBJECT_SELF via g_pAppManager->m_pClient->GetGameObject(&oidSelf) (0x461950).
 * 2. If the object exists and pObj->AsCreature() is non-null, reads pObj->AsCreature()->m_nCreatureField (+0x5C); otherwise explicitly sets nResult = -1.
 * 3. Pushes nResult onto the VM stack via StackPushInteger (0x694cf0) and returns 0 on success or -99 (0xFFFFFF9D) on stack push failure.
 * 
 * Compiler codegen notes:
 * Using an explicit else branch setting nResult = -1 and returning 0/-99 via !StackPushInteger reproduces the exact neg/sbb/and 0x63/add -99 branchless epilogue and single push ecx stack slot.
 */

class CCreatureObject {
public:
    uint32_t m_pad00[0x5C / 4];
    int m_nCreatureField; // +0x5C
};

class CGameObject {
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual CCreatureObject* AsCreature(); // +0x7C (slot 31)
};

class CClientExoApp {
public:
    CGameObject* GetGameObject(uint32_t* pObjectId);
};

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CAppManager {
public:
    uint32_t m_pad00[0x9C / 4];
    CVirtualMachine* m_pVirtualMachine; // +0x9C
    CClientExoApp* m_pClient;           // +0xA0
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCmdImplementer {
public:
    uint32_t m_pad00[2];
    uint32_t m_oidObjectSelf; // +0x08

    int ExecuteCommandGetCreatureProperty(int nCommandId, int nNumParameters);
};

int CVirtualMachineCmdImplementer::ExecuteCommandGetCreatureProperty(int nCommandId, int nNumParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    uint32_t oidSelf = m_oidObjectSelf;
    int nResult = -1;

    CClientExoApp* pClient = g_pAppManager->m_pClient;
    CGameObject* pObj = pClient->GetGameObject(&oidSelf);
    if (pObj != 0) {
        if (pObj->AsCreature() != 0) {
            nResult = pObj->AsCreature()->m_nCreatureField;
        } else {
            nResult = -1;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
