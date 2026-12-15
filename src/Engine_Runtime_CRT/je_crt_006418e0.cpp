// Function: je_crt_006418e0
// Address:  0x006418e0 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:47:07.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006418e0
/*
 * Notes:
 * CResHelper::SetResRef (341 B, __thiscall, 2 stack args, ret 0x8) binds a resource reference of type 0xbb9 (3001) to a BioWare Aurora CResHelper instance, managing CExoResMan reference lifetime and optional automatic resource requesting.
 * 
 * Parameters & Layout:
 * - `this` (CResHelper*, ECX): +0x04 `int m_bAutoRequest`, +0x08 `CRes* m_pRes` (0x34-byte object with virtual destructor), +0x0c `CResRef m_cResRef` (16-byte resource name).
 * - `cResRef` (const CResRef&, [esp+0x40]): target resource reference.
 * - `bSetAutoRequest` (int, [esp+0x44]): if non-zero, enables `m_bAutoRequest = 1` and invokes `m_pRes->Request()`.
 * - `g_pExoResMan`: global CExoResMan pointer for `Release`, `GetResObject`, and `SetResObject`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-outs if `cResRef == m_cResRef`.
 * 2. If `m_pRes != NULL` and `m_cResRef != ""`, cancels any pending request when `m_bAutoRequest` is set, calls `g_pExoResMan->Release(m_pRes)`, and deletes/nulls `m_pRes` if `Release` returns 0.
 * 3. If `cResRef == ""`, clears `m_pRes = NULL`, assigns `m_cResRef = ""`, and returns via an inline epilogue.
 * 4. Looks up `(cResRef, 0xbb9)` via `GetResObject`; if absent, allocates `new CRes()` (0x34 B, SEH-guarded) and registers it with `SetResObject`.
 * 5. If non-null, stores `m_pRes`, optionally sets `m_bAutoRequest = 1` and calls `Request()`, and updates `m_cResRef = cResRef`.
 * 
 * Codegen: MSVC 7.1 reserves 0x24 bytes on the stack for a 4-byte `&m_cResRef` spill plus two 16-byte temporary `CResRef` return values from `CResRef::operator=`.
 */

class CResRef {
public:
    char m_resRef[16];

    int operator==(const CResRef& cOther) const;
    int operator==(const char* sOther) const;
    int operator!=(const char* sOther) const;
    CResRef operator=(const CResRef& cOther);
    CResRef operator=(const char* sOther);
};

class CRes {
public:
    unsigned char m_pad04[0x30];

    CRes();
    virtual ~CRes();

    void CancelRequest();
    void Request();
};

class CExoResMan {
public:
    int Release(CRes* pRes);
    CRes* GetResObject(const CResRef& cResRef, uint16_t nResType);
    void SetResObject(const CResRef& cResRef, uint16_t nResType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    unsigned char m_pad00[0x04];
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bSetAutoRequest);
};

void CResHelper::SetResRef(const CResRef& cResRef, int bSetAutoRequest) {
    if (cResRef == m_cResRef) {
        return;
    }

    if (m_pRes != 0 && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->Release(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }

    if (cResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CRes* pRes = g_pExoResMan->GetResObject(cResRef, 0xbb9);
    if (pRes == 0) {
        pRes = new CRes();
        g_pExoResMan->SetResObject(cResRef, 0xbb9, pRes);
    }

    if (pRes != 0) {
        m_pRes = pRes;
        if (bSetAutoRequest) {
            m_bAutoRequest = 1;
            m_pRes->Request();
        }
        m_cResRef = cResRef;
    }
}
