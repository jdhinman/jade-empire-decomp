// Function: je_crt_00434230
// Address:  0x00434230 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:35:56.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00434230
/*
 * Notes:
 * CResHelper2DA::SetResRef rebinds a resource helper to a new resource reference of type 0x7E1 (2017, 2DA), releasing any prior resource object, looking up or allocating the new CRes2DA instance via CExoResMan, and optionally requesting it.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking `(const CResRef& cResRef, int bSetAutoRequest)` (`ret 0x8`).
 * - `CResHelper2DA` layout:
 *   - +0x00: vtable pointer
 *   - +0x04: `int m_bAutoRequest`
 *   - +0x08: `CRes* m_pRes`
 *   - +0x0C: `CResRef m_cResRef` (16-byte `char[16]`)
 * - `CRes2DA` derives from `CRes` (virtual destructor at vtable slot 0) with size 0x3C (60 bytes).
 * - Global `CExoResMan* g_pExoResMan` manages resource registration and lifetime.
 * 
 * Algorithm & Side Effects:
 * - Early-returns if `cResRef == m_cResRef`.
 * - If `m_pRes != NULL` and `m_cResRef != ""`, cancels any outstanding request when `m_bAutoRequest` is set, then calls `g_pExoResMan->ReleaseResObjectIfNotUsed(m_pRes)`. If the resource is no longer used (returns 0), deletes `m_pRes` via its virtual deleting destructor and clears `m_pRes = NULL`.
 * - If `cResRef == ""`, clears `m_pRes = NULL`, assigns `m_cResRef = ""`, and returns.
 * - Queries `g_pExoResMan->GetResObject(cResRef, 0x7E1)`. On cache miss, allocates `new CRes2DA()` (EH-guarded constructor), registers it via `SetResObject(cResRef, 0x7E1, pRes)`, and returns if allocation failed.
 * - Stores `m_pRes = pRes`, and if `bSetAutoRequest` is non-zero sets `m_bAutoRequest = 1` and calls `pRes->Request()`. Finally assigns `m_cResRef = cResRef`.
 * 
 * Compiler Codegen Notes:
 * - Value-returning `CResRef::operator=(const char*)` and `CResRef::operator=(const CResRef&)` allocate two hidden sret temporaries in the 0x24-byte stack frame without triggering `/GS` cookies since no named local `CResRef` exists.
 */

class CResRef {
public:
    char m_resRef[16];

    int operator==(const CResRef& rhs) const;
    int operator==(const char* szRhs) const;
    int operator!=(const char* szRhs) const;
    CResRef operator=(const CResRef& rhs);
    CResRef operator=(const char* szRhs);
};

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
    void Request();
};

class CRes2DA : public CRes {
public:
    unsigned char m_pad04[0x3c - 0x4];
    CRes2DA();
};

class CExoResMan {
public:
    int ReleaseResObjectIfNotUsed(CRes* pRes);
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper2DA {
public:
    virtual void OnResourceServiced();
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bSetAutoRequest);
};

void CResHelper2DA::SetResRef(const CResRef& cResRef, int bSetAutoRequest) {
    if (cResRef == m_cResRef) {
        return;
    }

    if (m_pRes && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->ReleaseResObjectIfNotUsed(m_pRes)) {
            if (m_pRes) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }

    if (cResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CRes* pRes = g_pExoResMan->GetResObject(cResRef, 0x7e1);
    if (!pRes) {
        pRes = new CRes2DA();
        g_pExoResMan->SetResObject(cResRef, 0x7e1, pRes);
        if (!pRes) {
            return;
        }
    }

    m_pRes = pRes;
    if (bSetAutoRequest) {
        m_bAutoRequest = 1;
        pRes->Request();
    }
    m_cResRef = cResRef;
}
