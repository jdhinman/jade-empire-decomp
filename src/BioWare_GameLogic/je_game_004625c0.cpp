// Function: je_game_004625c0
// Address:  0x004625c0 (2443 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:56:47.404Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004625c0
/*
 * Notes:
 * CObjectStorage::LoadGame(CResGFF* pResGFF, CExoString* pSavePath) (VA 0x004625c0, 2,443 bytes, .\cobjectstorage.cpp:1546) loads a saved game's active area and player creature from a root GFF archive plus either an in-progress scratch file or a base .SAV resource.
 * 
 * Parameters & Key Offsets:
 * - this (CObjectStorage*): m_aCreatures (+0x00, CObjectArray 0x18 B: m_pData/+0x00, m_nCount/+0x04, m_nAlloc/+0x08), m_aAreas (+0x18), m_bLoaded (+0x30).
 * - pResGFF: root save GFF containing PlayerCreature and AreaList; pSavePath: non-empty enables scratch-file loading.
 * - Key refs: g_pClientApp->m_pModule (+0xa0) -> m_nLoadMode (+0x350: 1 = player-only reload, 2 = preserve storage), g_pExoBase->m_pDebug (+0x08) and m_pAliasList (+0x0c), g_bForceAreaFlag1/2 ("jdk_03" override), CCreature pending strings (+0x9dc/+0x9e8/+0x9f4), CArea::m_sTag (+0x20).
 * 
 * Algorithm & Codegen:
 * Clears storage unless m_nLoadMode == 2, reads top-level struct and PlayerCreature, and handles m_nLoadMode == 1 early return. Resolves target area via PendingArea/PendingWP/PendingAreaFrom or CurrentArea (with jdk_03 override), reserves arrays, fetches AreaList[nAreaIndex] ResRef/Tag, tries SCRATCH:\INPROGRESS\<resref>.sav (returning 0 on error 3, falling back on non-zero) or loads CResGFF(0x809, "SAV ", resref) with error logging on failure, loads CArea and player creature, and copies pending transition strings. MSVC 7.1 (/O2 /GS /EHsc) uses a 0xd0 frame, /GS cookie from 16-byte CResRef, 22 SEH states (0x00..0x15), implicit converting constructors, inline getters/setters, and __forceinline CObjectArray::GetAt across all 630 instructions.
 */

extern const unsigned int g_nInvalidObjectId;
extern int g_bForceAreaFlag1;
extern int g_bForceAreaFlag2;

struct CExoString
{
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* pStr);
    ~CExoString();

    CExoString& operator=(const CExoString& rhs);
    int operator!=(const char* pStr) const;
    CExoString operator+(const CExoString& rhs) const;
    char* CStr() const;
    void __cdecl Format(const char* pFmt, ...);
};

struct CResRef
{
    char m_sResRef[16];

    CResRef();
    CResRef(const char* pStr);
    CResRef operator=(const CResRef& rhs);
    const char* GetResRefStr() const;
};

struct CResStruct
{
    unsigned int m_nId;

    CResStruct() : m_nId(0xffffffff) {}
};

struct CResList
{
    unsigned int m_nId;
    unsigned int m_nReserved;

    CResList() : m_nId(0xffffffff), m_nReserved(0xffffffff) {}
};

struct CObjectId
{
    unsigned int m_nId;

    CObjectId() : m_nId(g_nInvalidObjectId) {}
    void Build(int nArea1, int nType, int nArea2, int nArg3, int nArg4, int nArg5);
};

struct CResGFF
{
    int m_pad04[36];      // +0x04..+0x94 (vptr at +0x00)
    int m_bLoaded;        // +0x94
    int m_pad98[2];       // +0x98..+0xa0 (total 0xa0 bytes)

    virtual ~CResGFF();
    CResGFF();
    CResGFF(unsigned short nResType, const char* pHeader, const CResRef& resRef);

    int GetTopLevelStruct(CResStruct* pStruct);
    int GetStruct(CResStruct* pOutStruct, CResStruct* pParentStruct, const char* pLabel);
    int GetList(CResList* pOutList, CResStruct* pParentStruct, const char* pLabel);
    int GetListElement(CResStruct* pOutStruct, CResList* pList, unsigned int nIndex);
    CExoString ReadFieldCExoString(CResStruct* pStruct, const char* pLabel, int* pSuccess, const CExoString& sDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* pLabel, int* pSuccess, int nDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* pLabel, int* pSuccess, const CResRef& resDefault);
    int ReadFromFile(const char* pFileName);
};

struct CExoDebug
{
    void LogError(int nLine, const char* pFile, const char* pMessage);
};

struct CExoAliasList
{
    CExoString ResolveFileName(const CExoString& sFileName, unsigned short nResType, int bFlag);
};

struct CExoBase
{
    int m_pad00[2];
    CExoDebug* m_pDebug;         // +0x08
    CExoAliasList* m_pAliasList; // +0x0c
    CExoDebug* GetDebug() { return m_pDebug; }
    CExoAliasList* GetAliasList() { return m_pAliasList; }
};

extern CExoBase* g_pExoBase;

struct CGameModule
{
    int m_pad00[212]; // 0x350 / 4 = 212
    int m_nLoadMode;  // +0x350

    int GetAreaIndexByName(const CExoString& sAreaName);
};

struct CClientApp
{
    int m_pad00[40];
    CGameModule* m_pModule; // +0xa0
    CGameModule* GetModule() { return m_pModule; }
};

extern CClientApp* g_pClientApp;

struct CCreature
{
    int m_pad04[630];            // vptr (+0x00) + 630 ints = 0x9dc
    CExoString m_sPendingArea;   // +0x9dc
    CExoString m_sPendingWP;     // +0x9e8
    CExoString m_sPendingAreaFrom; // +0x9f4

    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual void VStub10();
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual int LoadFromGFF(CResGFF* pResGFF, CResStruct* pStruct); // +0x4c (19 * 4 = 0x4c)

    void SetPendingArea(const CExoString& sVal) { m_sPendingArea = sVal; }
    void SetPendingWP(const CExoString& sVal) { m_sPendingWP = sVal; }
    void SetPendingAreaFrom(const CExoString& sVal) { m_sPendingAreaFrom = sVal; }
};

struct CGameObject
{
    virtual void VStub00();
    virtual void VStub01();
    virtual void VStub02();
    virtual void VStub03();
    virtual void VStub04();
    virtual void VStub05();
    virtual void VStub06();
    virtual void VStub07();
    virtual void VStub08();
    virtual void VStub09();
    virtual CCreature* AsCreature(); // +0x28 (10 * 4 = 0x28)
    virtual void VStub11();
    virtual void VStub12();
    virtual void VStub13();
    virtual void VStub14();
    virtual void VStub15();
    virtual void VStub16();
    virtual void VStub17();
    virtual void VStub18();
    virtual void VStub19();
    virtual void VStub20();
    virtual void VStub21();
    virtual void VStub22();
    virtual void VStub23();
    virtual void VStub24();
    virtual void VStub25();
    virtual void VStub26();
    virtual void VStub27();
    virtual void VStub28();
    virtual void VStub29();
    virtual void VStub30();
    virtual void VStub31();
    virtual void VStub32();
    virtual void VStub33();
    virtual void VStub34();
    virtual void PostLoad(); // +0x8c (35 * 4 = 0x8c)
};

struct CArea
{
    int m_pad00[8];
    CExoString m_sTag; // +0x20

    int LoadArea(CResGFF* pAreaGFF, CResStruct* pTopStruct, CExoString* pAreaTag);
    void SetResRef(CResRef resRef);
};

struct CObjectArray
{
    CGameObject** m_pData;
    unsigned int m_nCount;
    unsigned int m_nAlloc;
    int m_pad0c[3]; // total 0x18 bytes

    void Reserve(int nArg0, int nType, int nArg2, int nArg3);

    __forceinline CGameObject* GetAt(unsigned int nIndex)
    {
        if (nIndex < m_nCount)
            return m_pData[nIndex];
        else if (nIndex < m_nAlloc)
            return m_pData[m_nCount];
        return 0;
    }
};

class CObjectStorage
{
public:
    CObjectArray m_aCreatures; // +0x00
    CObjectArray m_aAreas;     // +0x18
    int m_bLoaded;             // +0x30

    void ClearStorage();
    CArea* GetArea(CObjectId* pObjId);
    int LoadGame(CResGFF* pResGFF, CExoString* pSavePath);
};

int CObjectStorage::LoadGame(CResGFF* pResGFF, CExoString* pSavePath)
{
    CObjectId nAreaObjId;
    CResStruct rootStruct;
    CResStruct areaStruct;
    CResStruct playerStruct;
    CResStruct areaTopStruct;
    CResList areaList;
    CResRef resAreaRef;
    CExoString sAreaTag;
    CExoString sPendingArea;
    CExoString sPendingWP;
    CExoString sPendingAreaFrom;

    if (g_pClientApp->GetModule()->m_nLoadMode != 2)
    {
        ClearStorage();
    }

    if (!pResGFF->GetTopLevelStruct(&rootStruct))
    {
        return 0;
    }

    if (!pResGFF->GetStruct(&playerStruct, &rootStruct, "PlayerCreature"))
    {
        return 0;
    }

    if (g_pClientApp->GetModule()->m_nLoadMode == 1)
    {
        m_aCreatures.Reserve(0, 5, 1, 0);
        if (!m_aCreatures.GetAt(0)->AsCreature()->LoadFromGFF(pResGFF, &playerStruct))
        {
            return 0;
        }
        m_aCreatures.GetAt(0)->PostLoad();
        return 1;
    }

    int bSuccess = 0;
    sPendingArea = pResGFF->ReadFieldCExoString(&playerStruct, "PendingArea", &bSuccess, "");

    int nAreaIndex;
    if (bSuccess != 0)
    {
        sPendingWP = pResGFF->ReadFieldCExoString(&playerStruct, "PendingWP", &bSuccess, "");
        nAreaIndex = g_pClientApp->GetModule()->GetAreaIndexByName(sPendingArea);
        sPendingAreaFrom = pResGFF->ReadFieldCExoString(&playerStruct, "PendingAreaFrom", &bSuccess, "");
    }
    else
    {
        nAreaIndex = pResGFF->ReadFieldINT(&playerStruct, "CurrentArea", &bSuccess, 0);
        if (g_bForceAreaFlag1 != 0 || g_bForceAreaFlag2 != 0)
        {
            nAreaIndex = g_pClientApp->GetModule()->GetAreaIndexByName("jdk_03");
        }
    }

    if (g_pClientApp->GetModule()->m_nLoadMode != 2)
    {
        m_aCreatures.Reserve(0, 5, 1, 0);
    }
    m_aAreas.Reserve(0, 7, 1, 0);
    m_bLoaded = 1;

    if (!pResGFF->GetList(&areaList, &rootStruct, "AreaList"))
    {
        return 0;
    }

    if (!pResGFF->GetListElement(&areaStruct, &areaList, nAreaIndex))
    {
        return 0;
    }

    resAreaRef = pResGFF->ReadFieldCResRef(&areaStruct, "ResRef", &bSuccess, "");
    sAreaTag = pResGFF->ReadFieldCExoString(&areaStruct, "Tag", &bSuccess, "");

    CResGFF* pAreaGFF;
    int bLoadFromResource = 0;
    if (*pSavePath != "")
    {
        CExoString sScratchPath;
        sScratchPath.Format("SCRATCH:\\%s\\%s.sav", "INPROGRESS", resAreaRef.GetResRefStr());
        sScratchPath = g_pExoBase->GetAliasList()->ResolveFileName(sScratchPath, 0xffff, 0);
        pAreaGFF = new CResGFF();
        int nErr = pAreaGFF->ReadFromFile(sScratchPath.CStr());
        if (nErr != 0)
        {
            bLoadFromResource = 1;
        }
        if (nErr == 3)
        {
            return 0;
        }
    }
    else
    {
        bLoadFromResource = 1;
    }

    if (bLoadFromResource != 0)
    {
        pAreaGFF = new CResGFF(0x809, "SAV ", resAreaRef.GetResRefStr());
        if (!pAreaGFF->m_bLoaded)
        {
            g_pExoBase->GetDebug()->LogError(
                0x60a,
                ".\\cobjectstorage.cpp",
                (CExoString("Missing area resource ") + resAreaRef.GetResRefStr() + ".SAV").CStr());
        }
    }

    if (!pResGFF->GetTopLevelStruct(&areaTopStruct))
    {
        return 0;
    }

    nAreaObjId.Build(nAreaIndex, 7, nAreaIndex, 0, 1, 1);
    CArea* pArea = GetArea(&nAreaObjId);
    if (pArea == 0)
    {
        return 0;
    }

    if (!pArea->LoadArea(pAreaGFF, &areaTopStruct, &sAreaTag))
    {
        return 0;
    }

    delete pAreaGFF;

    pArea->SetResRef(resAreaRef);
    pArea->m_sTag = sAreaTag;

    if (!m_aCreatures.GetAt(0)->AsCreature()->LoadFromGFF(pResGFF, &playerStruct))
    {
        return 0;
    }

    if (g_pClientApp->GetModule()->m_nLoadMode != 2)
    {
        m_aCreatures.GetAt(0)->PostLoad();
    }

    if (sPendingWP != "")
    {
        m_aCreatures.GetAt(0)->AsCreature()->SetPendingArea(sPendingArea);
        m_aCreatures.GetAt(0)->AsCreature()->SetPendingWP(sPendingWP);
        m_aCreatures.GetAt(0)->AsCreature()->SetPendingAreaFrom(sPendingAreaFrom);
    }

    return 1;
}
