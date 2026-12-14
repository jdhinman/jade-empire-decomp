// Function: je_game_00482720
// Address:  0x00482720 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:33:04.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00482720
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetSubObjectState (0x00482720, 155 bytes) implements an NWScript virtual machine query command that pops a target object ID from the VM stack, resolves the game object, casts it via virtual slot +0x7c, reads its integer field at offset +0xa8, and pushes the result onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher providing default m_oidObject (+0x08).
 * - nCommandId (int), nParameters (int): Standard VM command handler parameters (cleaned via ret 8).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * - g_nLookupSuccessCode (0x006e8470): Byte constant returned by CServerExoApp::GetGameObject (0x004610b0) on success.
 * - CGameObject vtable +0x7c (AsSubObject): Returns a subtype pointer whose +0xa8 integer field is returned to the script.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes oid = m_oidObject and pops an object ID via pVM->StackPopObject(&oid) (0x00694ca0); returns VM error -100 (0xffffff9c) on failure.
 * 2. Resolves oid via GetServerExoApp()->GetGameObject(&oidLookup, &pObj).
 * 3. If lookup succeeds and pObj->AsSubObject() is non-null, reads m_nStateValue (+0xa8) via a second AsSubObject() call; otherwise sets nResult = 0.
 * 4. Pushes nResult via StackPushInteger (0x00694940), returning 0 or VM error -99 (0xffffff9d) branchlessly.
 */

#include "je_common.h"

struct CNWSObjectSubData {
    unsigned char m_pad00[0xA8];
    int m_nStateValue;
};

class CGameObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78();
    virtual CNWSObjectSubData* AsSubObject();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOut);
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    unsigned char GetGameObject(unsigned long* pObjectId, CGameObject** ppObject);
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;
extern unsigned char g_nLookupSuccessCode;

class CVirtualMachineCommands {
public:
    unsigned char m_pad00[0x08];
    unsigned long m_oidObject;

    int ExecuteCommandGetSubObjectState(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetSubObjectState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned long oid = m_oidObject;
    int nResult = 0;

    if (!pVM->StackPopObject(&oid)) {
        return -100;
    }

    CGameObject* pObj;
    unsigned long oidLookup = oid;
    if (g_pAppManager->GetServerExoApp()->GetGameObject(&oidLookup, &pObj) == g_nLookupSuccessCode) {
        CGameObject* pTarget = pObj;
        if (pTarget->AsSubObject() == 0) {
            nResult = 0;
        } else {
            nResult = pTarget->AsSubObject()->m_nStateValue;
        }
    }

    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}
