// Function: je_game_004e74a0
// Address:  0x004e74a0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:47:15.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e74a0
/*
 * Notes:
 * CHenchmanStoreManager::ResetHenchmanStore purges any existing henchman merchant store instances tagged "j00h_henchstorea" and creates a fresh store object initialized with the supplied loader arguments (nArg1, nArg2).
 * 
 * It begins by iterating all world objects of type 0x0e (store) using CGameWorld::GetFirstObject(0, 0xe, &nIter) and GetNextObject(0, 0xe, &nIter). For each store whose CExoString tag (+0x20) matches "j00h_henchstorea" (case-insensitively), it calls CGameWorld::DestroyObject(&pStore->m_nObjectId) (object ID at +0x08). After the cleanup pass, it constructs a new type-0x0e store object via CreateObject("", 0xe), implicitly constructing a 16-byte CResRef("") directly on the outgoing argument stack. If creation succeeds, it invokes virtual slot 19 (LoadStoreData(nArg1, nArg2) at vtable +0x4c), registers the store tag and object ID via RegisterObjectTag(&pNewStore->m_sTag, pNewStore->m_nObjectId, 1), and returns 1; otherwise it returns 0. Accessing CGameWorld through an inline CGameApp::GetWorld() getter and tracking bResult = 0 reproduces MSVC 7.1's exact eax/edx/esi register allocation and in-place CResRef construction.
 */

class CResRef {
public:
    unsigned char m_aData[16];
    CResRef(const char* pName);
};

class CExoString {
public:
    int EqualsIgnoreCase(const char* pOther);
};

class CStoreObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18();
    virtual void LoadStoreData(int nArg1, int nArg2);

    unsigned char m_pad04[0x4];
    int m_nObjectId;
    unsigned char m_pad0c[0x14];
    CExoString m_sTag;
};

class CGameWorld {
public:
    CStoreObject* GetFirstObject(int nAreaId, int nType, int* pIter);
    CStoreObject* GetNextObject(int nAreaId, int nType, int* pIter);
    void DestroyObject(int* pObjectId);
    CStoreObject* CreateObject(CResRef resRef, int nType);
    void RegisterObjectTag(CExoString* pTag, int nObjectId, int bActive);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    CGameWorld* GetWorld() { return m_pWorld; }
};

extern CGameApp* g_pGameApp;

class CHenchmanStoreManager {
public:
    int ResetHenchmanStore(int nArg1, int nArg2);
};

int CHenchmanStoreManager::ResetHenchmanStore(int nArg1, int nArg2) {
    int bResult = 0;
    int nIter;
    CStoreObject* pStore = g_pGameApp->GetWorld()->GetFirstObject(0, 0xe, &nIter);
    while (pStore) {
        if (pStore->m_sTag.EqualsIgnoreCase("j00h_henchstorea")) {
            g_pGameApp->GetWorld()->DestroyObject(&pStore->m_nObjectId);
        }
        pStore = g_pGameApp->GetWorld()->GetNextObject(0, 0xe, &nIter);
    }

    CStoreObject* pNewStore = g_pGameApp->GetWorld()->CreateObject("", 0xe);
    if (pNewStore) {
        pNewStore->LoadStoreData(nArg1, nArg2);
        g_pGameApp->GetWorld()->RegisterObjectTag(&pNewStore->m_sTag, pNewStore->m_nObjectId, 1);
        bResult = 1;
    }

    return bResult;
}
