// Function: je_crt_006415b0
// Address:  0x006415b0 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:47:17.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006415b0
/*
 * Notes:
 * CResHelper::SetResRef (__thiscall, this in ECX, 2 stack args: const CResRef& cResRef, int bAutoRequest, ret 0x8) binds a CResHelper instance for resource type 0xbc9 to a new CResRef, managing reference counting and demand-loading via g_pExoResMan (0x0076ad7c).
 * 
 * Layout of CResHelper:
 * - +0x00: vtable pointer
 * - +0x04: int m_bAutoRequest (1 when Request() has been issued)
 * - +0x08: CResData* m_pRes (cached resource object pointer, size 0x48, ctor 0x0064f980)
 * - +0x0c: CResRef m_cResRef (16-byte resource reference)
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if cResRef == m_cResRef (0x00654f60).
 * 2. If m_pRes is non-null and m_cResRef != "" (0x00654f00), cancels any pending request (0x00657890) when m_bAutoRequest is set, calls g_pExoResMan->ReleaseResObject(m_pRes) (0x00657dd0), and deletes/zeroes m_pRes if the release returns 0.
 * 3. If cResRef == "" (0x00654fc0), clears m_pRes, assigns m_cResRef = "" (0x00655210), and returns.
 * 4. Otherwise fetches or allocates+registers a 0x48-byte CResData via GetResObject/SetResObject (0x006559c0/0x00655a10, SEH state 0), stores m_pRes, optionally sets m_bAutoRequest=1 and calls Request() (0x00656c40), and assigns m_cResRef = cResRef (0x00655020). Both operator= overloads return CResRef by value, producing the 0x24-byte stack frame.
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

class CResData : public CRes
{
public:
    unsigned char m_pad04[0x44];

    CResData();
};

class CExoResMan
{
public:
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
    int ReleaseResObject(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper
{
public:
    virtual ~CResHelper();

    int m_bAutoRequest;
    CResData* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bAutoRequest);
};

void CResHelper::SetResRef(const CResRef& cResRef, int bAutoRequest)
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

    CResData* pRes = (CResData*)g_pExoResMan->GetResObject(cResRef, 0xbc9);
    if (!pRes)
    {
        pRes = new CResData();
        g_pExoResMan->SetResObject(cResRef, 0xbc9, pRes);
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
