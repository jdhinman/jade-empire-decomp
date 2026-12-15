// Function: je_anim_004fb210
// Address:  0x004fb210 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:41:48.355Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb210
/*
 * Notes:
 * Animation event script dispatcher (CAnimEventDispatcher::DispatchAnimEvent) in Animation_Skeleton.cpp (Jade Empire animation/scripting bridge).
 * 
 * Signature & Parameters:
 * - __thiscall on CAnimEventDispatcher (this in ECX, 1 stack arg int nEventType, ret 0x4, void return).
 * - Dispatches nEventType in range 0..3 via a 4-entry dense jump table.
 * 
 * Key Struct Offsets & Globals:
 * - CAnimEventDispatcher+0x18: unsigned int m_nObjectId (target game object ID).
 * - CAnimEventDispatcher+0x34: CResRef m_resScript0 (16-byte ResRef for event type 0).
 * - CAnimEventDispatcher+0x44: CResRef m_resScript1 (16-byte ResRef for event type 1).
 * - g_pAppManager+0x9c: CVirtualMachine* m_pVirtualMachine (RunScript).
 * - g_pAppManager+0xa0: CServerExoApp* m_pServerExoApp (GetGameObject).
 * - CGameObject vtable+0x24: CNWSCreature* AsCreature(); CNWSCreature vtable+0xc0: CResRef* GetScriptResRef(int).
 * 
 * Algorithm & Codegen:
 * 1. Default-constructs a 12-byte CExoString sScriptName under SEH state 0.
 * 2. Switch on nEventType: cases 0 and 1 convert m_resScript0 / m_resScript1 to sScriptName; cases 2 and 3 look up the creature for m_nObjectId and fetch script ResRef slots 0x1c and 0x1d respectively (sharing the tail GetScriptResRef/GetString call).
 * 3. If sScriptName is non-empty, executes it via m_pVirtualMachine->RunScript(&sScriptName, m_nObjectId, 1) and destroys sScriptName on exit.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nCategory;

    CExoString();
    ~CExoString();
};

class CResRef {
public:
    char m_resRef[16];

    void GetString(CExoString& sOut);
};

class CNWSCreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual CResRef* GetScriptResRef(int nEventIndex);
};

class CGameObject {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual CNWSCreature* AsCreature();
};

class CVirtualMachine {
public:
    void RunScript(CExoString* pScriptName, unsigned int nObjectId, int bValid);
};

class CServerExoApp {
public:
    CGameObject* GetGameObject(unsigned int& nObjectId);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CAnimEventDispatcher {
public:
    unsigned char m_pad00[0x18];
    unsigned int m_nObjectId;
    unsigned char m_pad1c[0x18];
    CResRef m_resScript0;
    CResRef m_resScript1;

    void DispatchAnimEvent(int nEventType);
};

void CAnimEventDispatcher::DispatchAnimEvent(int nEventType) {
    CExoString sScriptName;

    switch (nEventType) {
    case 0:
        m_resScript0.GetString(sScriptName);
        break;
    case 1:
        m_resScript1.GetString(sScriptName);
        break;
    case 2:
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CGameObject* pObj = pServer->GetGameObject(m_nObjectId);
            if (pObj != 0 && pObj->AsCreature() != 0) {
                CResRef* pRes = pObj->AsCreature()->GetScriptResRef(0x1c);
                pRes->GetString(sScriptName);
            }
        }
        break;
    case 3:
        {
            CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
            CGameObject* pObj = pServer->GetGameObject(m_nObjectId);
            if (pObj != 0 && pObj->AsCreature() != 0) {
                CResRef* pRes = pObj->AsCreature()->GetScriptResRef(0x1d);
                pRes->GetString(sScriptName);
            }
        }
        break;
    }

    if (sScriptName.m_sString != 0 && sScriptName.m_sString[0] != '\0') {
        unsigned int nObjId = m_nObjectId;
        CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
        pVM->RunScript(&sScriptName, nObjId, 1);
    }
}
