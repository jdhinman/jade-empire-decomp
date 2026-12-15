// Function: je_game_0047e350
// Address:  0x0047e350 (473 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:11:03.696Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e350
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandDisplayBarkString(int nCommandId, int nParameters) is an NWScript command handler that pops a target object ID and StrRef from the VM stack, resolves the target area, and displays a bark/floating text entry attributed to the player creature.
 * 
 * Key structures and offsets:
 * - CAppManager: m_pVirtualMachine at +0x9c, m_pWorld at +0xa0.
 * - CExoDisplayString (20 B): CExoString m_sText (+0x00, 12 B), int m_nStrRef (+0x0c, init -1), int m_nDisplayMode (+0x10, init 1).
 * - CGameObject: m_oid at +0x08, virtual AsArea() at vtable +0x7c (slot 31), virtual GetGender() at vtable +0xc4 (slot 49), GetArea(), and 11-argument DisplayBarkString.
 * 
 * Algorithm: pops oidObject via StackPopObject and nStrRef via StackPopInteger (returning -100 on either failure). Populates sDisplay (m_nStrRef = nStrRef, m_sText = "", m_nDisplayMode = 0). Looks up oidObject through CWorldManager::GetGameObject (inline wrapper passing by const ref); if null, falls back to GetCurrentArea(), else if not already an area, resolves pObj->GetArea(). Returns 0 silently if no area is found. Otherwise reads the player creature's m_oid and GetGender() into locals and calls pArea->DisplayBarkString(sDisplay, oidPlayer, bGender, "", 0, &nOutDuration, 1, 1, 1, 1, 0), returning 0. Hoisting oidPlayer/bGender and direct m_pWorld access match MSVC 7.1's exact evaluation order and 2-state EH frame.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    CExoString(const char* szStr);
    ~CExoString();
    CExoString& operator=(const char* szStr);
};

struct CExoDisplayString {
    CExoString m_sText;
    int m_nStrRef;
    int m_nDisplayMode;

    CExoDisplayString() : m_nStrRef(-1), m_nDisplayMode(1) {}
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pOutObj);
    int StackPopInteger(int* pOutInt);
};

class CGameObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual CGameObject* AsArea();          // +0x7c (slot 31)
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual unsigned char GetGender();      // +0xc4 (slot 49)

    unsigned char m_pad04[0x04];
    unsigned long m_oid;                    // +0x08

    CGameObject* GetArea();
    void DisplayBarkString(
        const CExoDisplayString& sDisplay,
        unsigned long oidSpeaker,
        unsigned char bGender,
        const CExoString& sVoiceOver,
        int nParam5,
        int* pOutParam6,
        int nParam7,
        int nParam8,
        int nParam9,
        int nParam10,
        int nParam11
    );
};

class CWorldManager {
public:
    CGameObject* GetGameObjectByRef(const unsigned long& oid);
    CGameObject* GetGameObject(unsigned long oid) {
        return GetGameObjectByRef(oid);
    }
    CGameObject* GetCurrentArea();
    CGameObject* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;     // +0x9c
    CWorldManager* m_pWorld;                // +0xa0

    CWorldManager* GetWorld() {
        return m_pWorld;
    }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandDisplayBarkString(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandDisplayBarkString(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoDisplayString sDisplay;
    unsigned long oidObject;
    int nStrRef;

    if (!pVM->StackPopObject(&oidObject)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStrRef)) {
        return -100;
    }

    sDisplay.m_nStrRef = nStrRef;
    sDisplay.m_sText = "";
    sDisplay.m_nDisplayMode = 0;

    CGameObject* pObj = g_pAppManager->m_pWorld->GetGameObject(oidObject);
    CGameObject* pArea = pObj;
    if (!pObj) {
        pArea = g_pAppManager->m_pWorld->GetCurrentArea();
    } else if (!pObj->AsArea()) {
        pArea = pObj->GetArea();
    }

    if (!pArea) {
        return 0;
    }

    unsigned long oidPlayer = g_pAppManager->m_pWorld->GetPlayerCreature()->m_oid;
    unsigned char bGender = g_pAppManager->m_pWorld->GetPlayerCreature()->GetGender();
    int nOutDuration;
    pArea->DisplayBarkString(
        sDisplay,
        oidPlayer,
        bGender,
        "",
        0,
        &nOutDuration,
        1,
        1,
        1,
        1,
        0
    );

    return 0;
}
