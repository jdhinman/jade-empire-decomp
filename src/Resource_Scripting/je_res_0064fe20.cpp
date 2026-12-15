// Function: je_res_0064fe20
// Address:  0x0064fe20 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:48:57.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fe20
/*
 * Notes:
 * CResHelperMDL::SetResRef binds a model resource helper (RESTYPE_MDL = 2002 / 0x7d2) to a new CResRef, releasing any previously bound CResMDL resource and optionally requesting the new one through the global resource manager.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CResHelperMDL instance.
 * - +0x04: m_bAutoRequest (non-zero if the helper auto-requests and cancels the bound resource).
 * - +0x08: m_pRes (CResMDL*, 0x34 bytes, inheriting virtual destructor from CRes).
 * - +0x0c: m_cResRef (16-byte CResRef).
 * - pResRef ([esp+0x38]): const CResRef* target resource reference.
 * - bAutoRequest ([esp+0x3c]): whether to set m_bAutoRequest = 1 and call Request() on the new resource.
 * - Global: g_pExoResMan (CExoResMan*).
 * 
 * Algorithm and Codegen:
 * 1. Early-returns if *pResRef == m_cResRef.
 * 2. If m_pRes is non-null and m_cResRef != "", cancels any active auto-request, calls g_pExoResMan->Release(m_pRes), and deletes/nulls m_pRes if release returns 0.
 * 3. If *pResRef == "", nulls m_pRes, assigns m_cResRef = "", and returns early.
 * 4. Looks up the resource via g_pExoResMan->Get(*pResRef, 2002); if absent, allocates new CResMDL() (0x34 bytes, guarded by an EH unwind state) and registers it with g_pExoResMan->Set.
 * 5. Stores m_pRes, optionally triggers Request(), and assigns m_cResRef = *pResRef (both operator= overloads return CResRef by value into 16-byte stack temporaries).
 */

class CResRef {
public:
    char m_resRef[16];

    int operator==(const CResRef& cOther) const;
    int operator==(const char* pszOther) const;
    int operator!=(const char* pszOther) const;
    CResRef operator=(const char* pszOther);
    CResRef operator=(const CResRef& cOther);
};

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
    void Request();
};

class CResMDL : public CRes {
public:
    unsigned char m_pad04[0x30];
    CResMDL();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
    CRes* Get(const CResRef& cResRef, unsigned short nType);
    void Set(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperMDL {
public:
    unsigned char m_pad00[0x4];
    int m_bAutoRequest;
    CResMDL* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef* pResRef, int bAutoRequest);
};

void CResHelperMDL::SetResRef(const CResRef* pResRef, int bAutoRequest) {
    if (*pResRef == m_cResRef) {
        return;
    }

    if (m_pRes != 0 && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->Release(m_pRes)) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }

    if (*pResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CResMDL* pRes = (CResMDL*)g_pExoResMan->Get(*pResRef, 2002);
    if (pRes == 0) {
        pRes = new CResMDL();
        g_pExoResMan->Set(*pResRef, 2002, pRes);
        if (pRes == 0) {
            return;
        }
    }

    m_pRes = pRes;
    if (bAutoRequest) {
        m_bAutoRequest = 1;
        pRes->Request();
    }

    m_cResRef = *pResRef;
}
