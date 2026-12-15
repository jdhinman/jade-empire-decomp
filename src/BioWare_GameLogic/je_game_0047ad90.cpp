// Function: je_game_0047ad90
// Address:  0x0047ad90 (494 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:31:00.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047ad90
/*
 * Notes:
 * Script debugger inspection helper (CVirtualMachineDebug::GetObjectDebugInfo) that resolves a game object ID and populates two heap-allocated key/value CExoString pairs reporting the object's runtime type and tag.
 * 
 * Parameters & Key Offsets:
 * - oidObject (unsigned int): game object ID passed by value and copied to a local for GetGameObject(const unsigned int&).
 * - pnCount (int*): output property count (set to 0 if lookup fails, 2 on success).
 * - ppNames / ppValues (CExoString**): output arrays receiving two newly allocated CExoString pointers each.
 * - g_pAppGlobals+0xa0: CClientAppManager* accessed via inline GetClientApp().
 * - CGameObject+0x20: m_sTag (CExoString).
 * 
 * Algorithm & Side Effects:
 * 1. Looks up the CGameObject via g_pAppGlobals->GetClientApp()->GetGameObject(oidLookup); if null, writes *pnCount = 0 and returns immediately.
 * 2. Allocates four CExoString instances via operator new (SEH states 0..3 -> -1), assigns "Type" and "Tag" to the name entries, copies pObj->m_sTag into the second value, and sets *pnCount = 2.
 * 3. Chains virtual type-cast probes (AsArea +0x2c, AsCreature +0x18, AsWaypoint +0x30, AsTrigger +0x24, AsPlaceable +0x3c, AsDoor +0x20, AsSoundObject +0x34) to assign the matching type string or "Invalid" via a shared tail CExoString::operator= call, then stores the four pointers into ppNames[0..1] and ppValues[0..1].
 * 
 * Codegen Notes:
 * - Using inline CAppGlobals::GetClientApp() hoists the client-app dereference before pushing &oidLookup, matching all 159 instructions and the 0x08-byte local frame exactly.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nFlags;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szText);
    CExoString& operator=(const CExoString& sOther);
};

class CGameObject {
public:
    virtual void SlotReserved0();
    virtual void SlotReserved1();
    virtual void SlotReserved2();
    virtual void SlotReserved3();
    virtual void SlotReserved4();
    virtual void SlotReserved5();
    virtual void* AsCreature();      // +0x18
    virtual void SlotReserved7();
    virtual void* AsDoor();          // +0x20
    virtual void* AsTrigger();       // +0x24
    virtual void SlotReserved10();
    virtual void* AsArea();          // +0x2c
    virtual void* AsWaypoint();      // +0x30
    virtual void* AsSoundObject();   // +0x34
    virtual void SlotReserved14();
    virtual void* AsPlaceable();     // +0x3c

    unsigned char m_padHeader[0x1c];
    CExoString m_sTag;               // +0x20
};

class CClientAppManager {
public:
    CGameObject* GetGameObject(const unsigned int& oidObject);
};

class CAppGlobals {
public:
    unsigned char m_padHeader[0xa0];
    CClientAppManager* m_pClientApp;

    CClientAppManager* GetClientApp() {
        return m_pClientApp;
    }
};

extern CAppGlobals* g_pAppGlobals;

class CVirtualMachineDebug {
public:
    void GetObjectDebugInfo(
        unsigned int oidObject,
        int* pnCount,
        CExoString** ppNames,
        CExoString** ppValues);
};

void CVirtualMachineDebug::GetObjectDebugInfo(
    unsigned int oidObject,
    int* pnCount,
    CExoString** ppNames,
    CExoString** ppValues) {
    unsigned int oidLookup = oidObject;
    CGameObject* pObj = g_pAppGlobals->GetClientApp()->GetGameObject(oidLookup);
    if (pObj == 0) {
        *pnCount = 0;
        return;
    }

    CExoString* pName0 = new CExoString();
    CExoString* pVal0 = new CExoString();
    CExoString* pName1 = new CExoString();
    CExoString* pVal1 = new CExoString();

    *pName0 = "Type";
    *pName1 = "Tag";
    *pVal1 = pObj->m_sTag;

    *pnCount = 2;

    if (pObj->AsArea() != 0) {
        *pVal0 = "Area";
    } else if (pObj->AsCreature() != 0) {
        *pVal0 = "Creature";
    } else if (pObj->AsWaypoint() != 0) {
        *pVal0 = "Waypoint";
    } else if (pObj->AsTrigger() != 0) {
        *pVal0 = "Trigger";
    } else if (pObj->AsPlaceable() != 0) {
        *pVal0 = "Placeable";
    } else if (pObj->AsDoor() != 0) {
        *pVal0 = "Door";
    } else if (pObj->AsSoundObject() != 0) {
        *pVal0 = "SoundObject";
    } else {
        *pVal0 = "Invalid";
    }

    ppNames[0] = pName0;
    ppValues[0] = pVal0;
    ppNames[1] = pName1;
    ppValues[1] = pVal1;
}
