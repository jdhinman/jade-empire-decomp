// Function: je_render_00402dd0
// Address:  0x00402dd0 (340 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:41:58.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402dd0
/*
 * Notes:
 * CArtPlaceableMesh::LoadFromResource (.\artplaceablemesh.cpp, line 178, __thiscall, this in ECX, 0 stack args, returns int) loads a placeable mesh resource (type 0x805) for the CResRef stored at this+0x0c via g_pExoResMan (0x0076ad7c).
 * 
 * Algorithm and side effects:
 * 1. Checks g_pExoResMan->Exists(m_cResRef, 0x805, 0) (0x00657540); returns 0 immediately if the resource does not exist.
 * 2. Fetches the CRes* via GetResObject (0x006559c0); if null, allocates a 0x38-byte CResPlaceableMesh (ctor 0x00478400, SEH state 0) and registers it with SetResObject (0x00655a10).
 * 3. Calls pRes->Demand() (vtable +0x04). On success, fetches the resource object again (asserting via g_pExoBase->m_pExoDebug->Assert(178, ".\\artplaceablemesh.cpp", 0) at 0x006531f0 if null), calls pRes2->Demand(), invokes CArtPlaceableMeshLoader::Load(this, pRes2->GetData(), pRes2->GetSize()) (0x00404500), and calls pRes2->Release() (vtable +0x18).
 * 4. Releases both resource references via ReleaseResObject (0x00657dd0), deleting any object whose release returns 0 (scalar deleting dtor at vtable +0x00).
 * 
 * Codegen: Declaring CArtPlaceableMeshLoader in outer scope keeps its 4-byte slot distinct from the operator new temporary, producing sub esp, 0x8 and matching all 118 instructions.
 */

struct CResRef
{
    char m_resRef[16];
};

class CRes
{
public:
    virtual ~CRes();
    virtual int Demand();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void Release();

    void* GetData();
    unsigned int GetSize();
};

class CResPlaceableMesh : public CRes
{
public:
    unsigned char m_pad04[0x34];

    CResPlaceableMesh();
};

class CExoResMan
{
public:
    int Exists(const CResRef& cResRef, unsigned short nType, unsigned int* pTable);
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
    int ReleaseResObject(CRes* pRes);
};

class CExoDebug
{
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase
{
public:
    int m_nPad0;
    int m_nPad4;
    CExoDebug* m_pExoDebug;
};

class CArtPlaceableMesh;

class CArtPlaceableMeshLoader
{
public:
    int m_nDummy;

    int Load(CArtPlaceableMesh* pMesh, void* pData, unsigned int nSize);
};

extern CExoResMan* g_pExoResMan;
extern CExoBase* g_pExoBase;

class CArtPlaceableMesh
{
public:
    unsigned char m_pad00[0x0c];
    CResRef m_cResRef;

    int LoadFromResource();
};

int CArtPlaceableMesh::LoadFromResource()
{
    int bResult = 0;
    if (!g_pExoResMan->Exists(m_cResRef, 0x805, 0))
    {
        return 0;
    }

    CArtPlaceableMeshLoader loader;
    CRes* pRes = g_pExoResMan->GetResObject(m_cResRef, 0x805);
    if (!pRes)
    {
        pRes = new CResPlaceableMesh();
        g_pExoResMan->SetResObject(m_cResRef, 0x805, pRes);
    }

    if (pRes->Demand())
    {
        CRes* pRes2 = g_pExoResMan->GetResObject(m_cResRef, 0x805);
        if (!pRes2)
        {
            g_pExoBase->m_pExoDebug->Assert(178, ".\\artplaceablemesh.cpp", 0);
        }

        if (pRes2->Demand())
        {
            bResult = loader.Load(this, pRes2->GetData(), pRes2->GetSize());
            pRes2->Release();
        }

        if (!g_pExoResMan->ReleaseResObject(pRes2))
        {
            delete pRes2;
        }

        pRes->Release();
    }

    if (!g_pExoResMan->ReleaseResObject(pRes))
    {
        delete pRes;
    }

    return bResult;
}
