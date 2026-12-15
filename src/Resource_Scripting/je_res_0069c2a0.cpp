// Function: je_res_0069c2a0
// Address:  0x0069c2a0 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:50:02.921Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0069c2a0
/*
 * Notes:
 * CResHelperNCS::SetResRef binds a compiled NWScript resource helper (RESTYPE_NCS = 2009 / 0x7d9) to a new CResRef, releasing any previously bound CResNCS resource and optionally issuing an asynchronous request through the global resource manager.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CResHelperNCS instance.
 * - +0x04: m_bAutoRequest (tracks whether an active request must be canceled on rebind).
 * - +0x08: m_pRes (CResNCS*, 0x34 bytes, derived from CRes with virtual destructor).
 * - +0x0c: m_cResRef (16-byte CResRef).
 * - pResRef ([esp+0x38]): const CResRef* target script resource name.
 * - bAutoRequest ([esp+0x3c]): when non-zero, sets m_bAutoRequest = 1 and invokes Request().
 * - Global: g_pExoResMan (CExoResMan*).
 * 
 * Algorithm and Codegen:
 * 1. Returns immediately if *pResRef == m_cResRef.
 * 2. If m_pRes != NULL and m_cResRef != "", cancels any active request, releases m_pRes via g_pExoResMan->Release, and deletes/nulls m_pRes when Release returns 0.
 * 3. If *pResRef == "", nulls m_pRes, assigns m_cResRef = "", and returns early.
 * 4. Fetches or allocates new CResNCS() (0x34 bytes, EH-guarded) via g_pExoResMan->Get/Set for type 2009, binds m_pRes, optionally calls Request(), and assigns m_cResRef = *pResRef (value-returning CResRef::operator=).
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

class CResNCS : public CRes {
public:
    unsigned char m_pad04[0x30];
    CResNCS();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
    CRes* Get(const CResRef& cResRef, unsigned short nType);
    void Set(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperNCS {
public:
    unsigned char m_pad00[0x4];
    int m_bAutoRequest;
    CResNCS* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef* pResRef, int bAutoRequest);
};

void CResHelperNCS::SetResRef(const CResRef* pResRef, int bAutoRequest) {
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

    CResNCS* pRes = (CResNCS*)g_pExoResMan->Get(*pResRef, 2009);
    if (pRes == 0) {
        pRes = new CResNCS();
        g_pExoResMan->Set(*pResRef, 2009, pRes);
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
