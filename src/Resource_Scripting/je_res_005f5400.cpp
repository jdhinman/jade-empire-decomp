// Function: je_res_005f5400
// Address:  0x005f5400 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:05:13.432Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_005f5400
/*
 * Notes:
 * CResHelperSound::SetResRef binds a resource helper for Aurora resource type 11 (0x0b) to a new CResRef, releasing any previously bound CResSound resource and optionally issuing a load request through g_pExoResMan.
 * 
 * Parameters and Key Offsets:
 * - this (ECX): CResHelperSound instance.
 * - +0x04: m_bAutoRequest (tracks whether an active request must be canceled on rebind).
 * - +0x08: m_pRes (CResSound*, 0x28 bytes, deriving from 0x20-byte CRes with virtual destructor and m_bFlag at +0x20).
 * - +0x0c: m_cResRef (16-byte CResRef).
 * - pResRef ([esp+0x38]): const CResRef* target resource reference.
 * - bAutoRequest ([esp+0x3c]): when non-zero, sets m_bAutoRequest = 1 and invokes Request().
 * - Global: g_pExoResMan (CExoResMan*).
 * 
 * Algorithm and Codegen:
 * 1. Early-returns if *pResRef == m_cResRef.
 * 2. If m_pRes != NULL and m_cResRef != "", cancels any active request, calls g_pExoResMan->Release(m_pRes), and deletes/nulls m_pRes when Release returns 0.
 * 3. If *pResRef == "", nulls m_pRes, assigns m_cResRef = "", and returns early.
 * 4. Looks up or allocates new CResSound() (0x28 bytes, EH-guarded, with inline constructor calling CRes::CRes(), installing CResSound vftable, and setting m_bFlag = 1) via g_pExoResMan->Get/Set for type 11, binds m_pRes, optionally calls Request(), and assigns m_cResRef = *pResRef.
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
    unsigned char m_pad04[0x1c];

    CRes();
    virtual ~CRes();
    void CancelRequest();
    void Request();
};

class CResSound : public CRes {
public:
    int m_bFlag;
    int m_nReserved;

    CResSound() : CRes() {
        m_bFlag = 1;
    }
    virtual ~CResSound();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
    CRes* Get(const CResRef& cResRef, unsigned short nType);
    void Set(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperSound {
public:
    unsigned char m_pad00[0x4];
    int m_bAutoRequest;
    CResSound* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef* pResRef, int bAutoRequest);
};

void CResHelperSound::SetResRef(const CResRef* pResRef, int bAutoRequest) {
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

    CResSound* pRes = (CResSound*)g_pExoResMan->Get(*pResRef, 11);
    if (pRes == 0) {
        pRes = new CResSound();
        g_pExoResMan->Set(*pResRef, 11, pRes);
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
