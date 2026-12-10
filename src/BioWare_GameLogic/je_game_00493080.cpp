// Function: je_game_00493080
// Address:  0x00493080 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:14:05.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493080
/*
 * Notes:
 * CVirtualMachineCmdImplementer::ExecuteCommandSetTargetState (0x00493080, 111 bytes, BioWare_GameLogic.cpp) implements an NWScript virtual machine command that updates an integer state field on the active world object if it matches object type 0x1070.
 * 
 * Parameters & Layout:
 * - this (CVirtualMachineCmdImplementer*): NWScript VM command implementer (ret 0x8).
 * - Global g_pAppManager (0x0076C924): provides m_pVirtualMachine (+0x9C) and m_pClientExoApp (+0xA0), which holds CGameWorldManager* m_pWorldManager at offset +0x124.
 * - CGameWorldManager: vtable slot +0x90 (GetTargetObject(int nSlot)) resolves the object for slot -1.
 * - CGameWorldObject: vtable slot +0x10 (GetObjectType()) returns the runtime type ID; m_nStateValue resides at offset +0x1C0.
 * 
 * Algorithm & Side Effects:
 * Pops one integer parameter nValue from the VM stack via StackPopInteger (0x006948F0); returns -100 (0xFFFFFF9C) on stack underflow. Next retrieves pWorld = g_pAppManager->m_pClientExoApp->m_pWorldManager. If pWorld is non-null and pWorld->GetTargetObject(-1)->GetObjectType() == 0x1070, invokes pWorld->GetTargetObject(-1) a second time and writes nValue into offset +0x1C0 of the returned object. Always returns 0 after a successful pop.
 * 
 * Modding & Codegen Notes:
 * Type check 0x1070 guards writes to the object state field at +0x1C0 against mismatched entity subclasses. Calling GetTargetObject(-1) twice without caching in a local matches MSVC 7.1's back-to-back virtual calls through [esi] and preserves exact scratch register allocation.
 */

#include "je_common.h"

class CGameWorldObject {
public:
    virtual void Pad00() = 0;
    virtual void Pad01() = 0;
    virtual void Pad02() = 0;
    virtual void Pad03() = 0;
    virtual int GetObjectType() = 0;

    unsigned char m_pad04[0x1BC];
    int m_nStateValue;
};

class CGameWorldManager {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0;
    virtual void Pad03() = 0; virtual void Pad04() = 0; virtual void Pad05() = 0;
    virtual void Pad06() = 0; virtual void Pad07() = 0; virtual void Pad08() = 0;
    virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0;
    virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad20() = 0;
    virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void Pad27() = 0; virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0;
    virtual void Pad33() = 0; virtual void Pad34() = 0; virtual void Pad35() = 0;
    virtual CGameWorldObject* GetTargetObject(int nSlot) = 0;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pnOutValue);
};

struct CClientExoApp {
    unsigned char m_pad00[0x124];
    CGameWorldManager* m_pWorldManager;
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
    int ExecuteCommandSetTargetState(int nCommandId, int nNumParams);
};

int CVirtualMachineCmdImplementer::ExecuteCommandSetTargetState(int nCommandId, int nNumParams) {
    int nValue;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    CGameWorldManager* pWorld = g_pAppManager->GetClientExoApp()->m_pWorldManager;
    if (pWorld && pWorld->GetTargetObject(-1)->GetObjectType() == 0x1070) {
        pWorld->GetTargetObject(-1)->m_nStateValue = nValue;
    }
    return 0;
}
