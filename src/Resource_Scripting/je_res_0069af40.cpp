// Function: je_res_0069af40
// Address:  0x0069af40 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:49:36.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069af40
/*
 * Notes:
 * CResScriptHelper::SetResRef (__thiscall, this in ECX, 2 stack args: const CResRef& cResRef, int bAutoRequest, ret 0x8) is a CResHelper instantiation for script resource type 0x811 (NCS) that binds the helper to a new CResRef and manages reference counting and demand-loading via g_pExoResMan (0x0076ad7c).
 * 
 * Layout of CResScriptHelper:
 * - +0x00: vtable pointer
 * - +0x04: int m_bAutoRequest (set to 1 when Request() is issued)
 * - +0x08: CResScript* m_pRes (cached resource object pointer, size 0x34, ctor 0x0069c500)
 * - +0x0c: CResRef m_cResRef (16-byte resource reference)
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if cResRef == m_cResRef (0x00654f60).
 * 2. If m_pRes is non-null and m_cResRef != "" (0x00654f00), cancels any pending request (0x00657890) when m_bAutoRequest is set, calls g_pExoResMan->ReleaseResObject(m_pRes) (0x00657dd0), and deletes/zeroes m_pRes if the release returns 0.
 * 3. If cResRef == "" (0x00654fc0), zeroes m_pRes, assigns m_cResRef = "" (0x00655210), and returns.
 * 4. Otherwise fetches or allocates+registers a 0x34-byte CResScript via GetResObject/SetResObject (0x006559c0/0x00655a10, SEH state 0), stores m_pRes, optionally sets m_bAutoRequest=1 and calls Request() (0x00656c40), and assigns m_cResRef = cResRef (0x00655020).
 */

class CResRef
{
public:
    char m_resRef[16];

    int operator==(const CResRef& cOther) const;
    int operator!=(const char* szOther) const;
    int operator==(const char* szOther) const;
    CResRef operator=(const char* szOther);
    CResRef operator=(const CResRef& cOther);
};

class CRes
{
public:
    virtual ~CRes();
    void CancelRequest();
    void Request();
};

class CResScript : public CRes
{
public:
    unsigned char m_pad04[0x30];

    CResScript();
};

class CExoResMan
{
public:
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResScriptHelper
{
public:
    virtual ~CResScriptHelper();

    int m_bAutoRequest;
    CResScript* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bAutoRequest);
};

void CResScriptHelper::SetResRef(const CResRef& cResRef, int bAutoRequest)
{
    if (cResRef == m_cResRef)
    {
        return;
    }

    if (m_pRes && m_cResRef != "")
    {
        if (m_bAutoRequest)
        {
            m_pRes->CancelRequest();
        }

        if (!g_pExoResMan->ReleaseResObject(m_pRes))
        {
            delete m_pRes;
            m_pRes = 0;
        }
    }

    if (cResRef == "")
    {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CResScript* pRes = (CResScript*)g_pExoResMan->GetResObject(cResRef, 0x811);
    if (!pRes)
    {
        pRes = new CResScript();
        g_pExoResMan->SetResObject(cResRef, 0x811, pRes);
        if (!pRes)
        {
            return;
        }
    }

    m_pRes = pRes;
    if (bAutoRequest)
    {
        m_bAutoRequest = 1;
        pRes->Request();
    }

    m_cResRef = cResRef;
}
