// Function: je_crt_00641e70
// Address:  0x00641e70 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:49:21.731Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641e70
/*
 * Notes:
 * CResDataHelper::SetResRef (VA 0x00641E70, 341 bytes) is the BioWare Aurora Engine CResHelper<CResData, 0x0BC3>::SetResRef(const CResRef&, int32_t) template instantiation for resource type 0x0BC3 (3011).
 * 
 * Object layout (this):
 * - +0x00: vtable pointer
 * - +0x04: int32_t m_bAutoRequest (non-zero if an asynchronous resource request is active)
 * - +0x08: CResData* m_pRes (pointer to the managed 0x34-byte CRes subclass instance)
 * - +0x0C: CResRef m_cResRef (16-byte resource reference name)
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if cNewResRef == m_cResRef.
 * 2. If m_pRes is non-null and m_cResRef != "", cancels any active request when m_bAutoRequest is set, then calls g_pExoResMan->ReleaseResObject(m_pRes). If ReleaseResObject returns 0 (unreferenced/untracked), deletes m_pRes via its virtual deleting destructor and clears m_pRes to NULL.
 * 3. If cNewResRef == "", clears m_pRes to NULL, assigns m_cResRef = "", and returns early.
 * 4. Queries g_pExoResMan->GetResObject(cNewResRef, 0x0BC3). If not cached, allocates a new 0x34-byte CResData object (guarded by C++ EH state 0 for operator delete on constructor throw) and registers it via g_pExoResMan->SetResObject(cNewResRef, 0x0BC3, pRes). Returns early if allocation returned NULL.
 * 5. Stores m_pRes = pRes; if bAutoRequest is non-zero, sets m_bAutoRequest = 1 and calls pRes->Request(). Finally assigns m_cResRef = cNewResRef.
 * 
 * Codegen note: CResRef::operator= returns a CResRef by value (16-byte hidden sret temporaries at [esp+0x10] and [esp+0x20]), yielding the exact 0x24-byte local frame with saved &m_cResRef at [esp+0x0C].
 */

class CResRef {
public:
    int32_t operator==(const CResRef& rhs) const;
    int32_t operator==(const char* pszName) const;
    int32_t operator!=(const char* pszName) const;
    CResRef operator=(const CResRef& rhs);
    CResRef operator=(const char* pszName);

    char m_resRef[16];
};

class CResData {
public:
    CResData();
    virtual ~CResData();

    void CancelRequest();
    void Request();

    unsigned char m_pad04[0x30];
};

class CExoResMan {
public:
    CResData* GetResObject(const CResRef& cResRef, uint16_t nType);
    void SetResObject(const CResRef& cResRef, uint16_t nType, CResData* pRes);
    int32_t ReleaseResObject(CResData* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResDataHelper {
public:
    virtual ~CResDataHelper();
    void SetResRef(const CResRef& cNewResRef, int32_t bAutoRequest);

    int32_t m_bAutoRequest;
    CResData* m_pRes;
    CResRef m_cResRef;
};

void CResDataHelper::SetResRef(const CResRef& cNewResRef, int32_t bAutoRequest) {
    if (cNewResRef == m_cResRef) {
        return;
    }

    if (m_pRes && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->ReleaseResObject(m_pRes)) {
            if (m_pRes) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }

    if (cNewResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CResData* pRes = g_pExoResMan->GetResObject(cNewResRef, 0x0BC3);
    if (!pRes) {
        pRes = new CResData();
        g_pExoResMan->SetResObject(cNewResRef, 0x0BC3, pRes);
        if (!pRes) {
            return;
        }
    }

    m_pRes = pRes;
    if (bAutoRequest) {
        m_bAutoRequest = 1;
        pRes->Request();
    }

    m_cResRef = cNewResRef;
}
