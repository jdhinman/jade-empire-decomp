// Function: je_crt_004290e0
// Address:  0x004290e0 (899 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:11:51.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004290e0
/*
 * Notes:
 * CServerExoAppInternal::UnloadCurrentArea() (0x004290e0, 899 bytes, __thiscall) performs full teardown of the currently loaded Jade Empire area, releasing module buffers, resetting client target state, destroying the global area tracker, and unloading the four area data pack archives from the resource manager.
 * 
 * Struct layout and globals:
 * - CServerExoAppInternal: +0x11c m_oidCurrentArea (CObjectId, 4 B), +0x120 m_bIsUnloading (int guard flag), +0x124 m_pSubSystem124 (virtual ResetState at vtable +0x8c).
 * - CGameModule: +0x7ec m_pBuffer7EC (heap buffer freed via CRT free() and zeroed).
 * - CArea: +0x0c m_resAreaName (CResRef, 16 B); GetSubResRef() returns secondary CResRef.
 * - Globals: g_oidInvalid (0xffffffff), g_nLookupSuccess (uint8_t lookup status byte), g_pClientExoApp, g_pAreaTracker (virtual dtor at vtable +0x00), g_pResourceManager.
 * 
 * Algorithm and side effects:
 * 1. Early-returns if m_bIsUnloading != 0 or m_oidCurrentArea == g_oidInvalid.
 * 2. Calls m_pSubSystem124->ResetState(0, 1), retrieves the active module via GetModule(0, 5, 0, 1), frees and nulls m_pBuffer7EC.
 * 3. If g_pClientExoApp->HasActiveTarget() returns non-zero (uint16_t), clears the client target with SetTargetObject(g_oidInvalid) passed by value.
 * 4. Resolves m_oidCurrentArea via GetObjectById(&m_oidCurrentArea, &pObj) and casts via virtual AsArea() (+0x2c).
 * 5. If pArea == 0, deletes and nulls g_pAreaTracker and returns.
 * 6. Otherwise calls pArea->PreUnload(), snapshots area and sub-area names into local CExoStrings, runs CleanupAreaState1(), CleanupAreaState2(), and FlushGlobalCaches(), deletes and nulls g_pAreaTracker, then constructs and unloads four pack paths via g_pResourceManager->UnloadPack(&sPath):
 *    - "HD0:\\Data\\" + sAreaName + "\\" + sSubName
 *    - "HD0:\\Data\\" + sAreaName + "\\" + sSubName + "-a"
 *    - "HD0:\\Data\\" + sAreaName
 *    - "HD0:\\Data\\" + sAreaName + "-a"
 * 
 * Compiler codegen notes:
 * Defining CObjectId with an explicit inline copy constructor reproduces the exact by-value stack slot copy and spill at [esp+0x18], while writing if (pArea != 0) { ... } else { delete g_pAreaTracker; } places the null-area cleanup at the function tail and locks MSVC 7.1's exact scratch-register phase across all 244 instructions.
 */

#include "je_common.h"

extern "C" void free(void* pBlock);

class CResRefLocal {
public:
    int m_nData[4];
    const char* CStr() const;
};

class CExoStringLocal {
public:
    char* m_sString;
    int m_nBufferLength;
    int m_nAllocTag;

    CExoStringLocal();
    CExoStringLocal(const char* szText);
    ~CExoStringLocal();

    CExoStringLocal& operator=(const CExoStringLocal& rhs);
    CExoStringLocal& operator=(const char* szText);
    CExoStringLocal operator+(const CExoStringLocal& rhs) const;
};

struct CObjectId {
    uint32_t m_nId;

    CObjectId(const CObjectId& rhs) {
        m_nId = rhs.m_nId;
    }
};

extern CObjectId g_oidInvalid;
extern uint8_t g_nLookupSuccess;

class CAreaTracker {
public:
    virtual ~CAreaTracker();
};

extern CAreaTracker* g_pAreaTracker;

class CResourceManager {
public:
    void UnloadPack(CExoStringLocal* pPath);
};

extern CResourceManager* g_pResourceManager;

class CArea {
public:
    int m_nPad00[3];
    CResRefLocal m_resAreaName;

    void PreUnload();
    CResRefLocal* GetSubResRef();
};

class CGameObject {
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
    virtual CArea* AsArea();
};

class CGameModule {
public:
    int m_nPad00[507];
    void* m_pBuffer7EC;
};

class CSubSystem124 {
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
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void ResetState(int nArg1, int nArg2);
};

class CClientExoApp {
public:
    uint16_t HasActiveTarget();
    void SetTargetObject(CObjectId oidTarget);
};

extern CClientExoApp* g_pClientExoApp;
extern void FlushGlobalCaches();

class CServerExoAppInternal {
public:
    int m_nPad00[71];
    CObjectId m_oidCurrentArea;
    int m_bIsUnloading;
    CSubSystem124* m_pSubSystem124;

    CGameModule* GetModule(int a, int b, int c, int d);
    uint8_t GetObjectById(CObjectId* pOid, CGameObject** ppObj);
    void CleanupAreaState1();
    void CleanupAreaState2();

    void UnloadCurrentArea();
};

void CServerExoAppInternal::UnloadCurrentArea() {
    if (m_bIsUnloading != 0) {
        return;
    }
    if (m_oidCurrentArea.m_nId == g_oidInvalid.m_nId) {
        return;
    }

    m_pSubSystem124->ResetState(0, 1);

    CGameModule* pModule = GetModule(0, 5, 0, 1);
    free(pModule->m_pBuffer7EC);
    pModule->m_pBuffer7EC = 0;

    if (g_pClientExoApp->HasActiveTarget() != 0) {
        g_pClientExoApp->SetTargetObject(g_oidInvalid);
    }

    CGameObject* pObj;
    if (GetObjectById(&m_oidCurrentArea, &pObj) != g_nLookupSuccess) {
        return;
    }

    CArea* pArea = pObj->AsArea();
    if (pArea != 0) {
        pArea->PreUnload();
        CExoStringLocal sAreaName(pArea->m_resAreaName.CStr());
        CExoStringLocal sSubName(pArea->GetSubResRef()->CStr());

        CleanupAreaState1();
        CleanupAreaState2();
        FlushGlobalCaches();

        if (g_pAreaTracker != 0) {
            delete g_pAreaTracker;
        }
        g_pAreaTracker = 0;

        CExoStringLocal sPath;
        sPath = "HD0:\\Data\\";
        sPath = sPath + sAreaName;
        sPath = sPath + "\\";
        sPath = sPath + sSubName;
        g_pResourceManager->UnloadPack(&sPath);

        sPath = sPath + "-a";
        g_pResourceManager->UnloadPack(&sPath);

        sPath = "HD0:\\Data\\";
        sPath = sPath + sAreaName;
        g_pResourceManager->UnloadPack(&sPath);

        sPath = sPath + "-a";
        g_pResourceManager->UnloadPack(&sPath);
    } else {
        if (g_pAreaTracker != 0) {
            delete g_pAreaTracker;
        }
        g_pAreaTracker = 0;
    }
}
