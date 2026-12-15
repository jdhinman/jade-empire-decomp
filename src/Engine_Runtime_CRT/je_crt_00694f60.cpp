// Function: je_crt_00694f60
// Address:  0x00694f60 (341 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:50:49.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694f60
/*
 * Notes:
 * CResHelperNCS::SetResRef (341 B, __thiscall, 2 stack args, ret 0x8) binds a compiled script resource reference of type 0x7da (2010, RES_TYPE_NCS) to a BioWare Aurora CResHelper instance, handling CExoResMan lookup/release and optional automatic demand.
 * 
 * Parameters & Layout:
 * - `this` (CResHelperNCS*, ECX): +0x04 `int m_bAutoRequest`, +0x08 `CResNCS* m_pRes` (0x34-byte object with virtual destructor), +0x0c `CResRef m_cResRef` (16-byte resource identifier).
 * - `cResRef` (const CResRef&, [esp+0x40]): target compiled script resource reference.
 * - `bSetAutoRequest` (int, [esp+0x44]): if non-zero, sets `m_bAutoRequest = 1` and invokes `m_pRes->Request()`.
 * - `g_pExoResMan`: global CExoResMan pointer for `Release`, `GetResObject`, and `SetResObject`.
 * 
 * Algorithm & Side Effects:
 * 1. Returns early when `cResRef == m_cResRef`.
 * 2. When `m_pRes != NULL` and `m_cResRef != ""`, cancels any active request if `m_bAutoRequest` is set, calls `g_pExoResMan->Release(m_pRes)`, and deletes/nulls `m_pRes` when `Release` returns 0.
 * 3. When `cResRef == ""`, clears `m_pRes = NULL`, assigns `m_cResRef = ""`, and exits via an inline epilogue.
 * 4. Queries `GetResObject(cResRef, 0x7da)`; on miss, allocates `new CResNCS()` (0x34 B, SEH-protected) and registers it via `SetResObject`.
 * 5. If non-null, stores `m_pRes`, optionally sets `m_bAutoRequest = 1` and calls `Request()`, and updates `m_cResRef = cResRef`.
 * 
 * Codegen: MSVC 7.1 reserves a 0x24-byte local frame for a 4-byte `&m_cResRef` spill plus two 16-byte temporary `CResRef` return values from `CResRef::operator=`.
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

class CResNCS {
public:
    unsigned char m_pad04[0x30];

    CResNCS();
    virtual ~CResNCS();

    void CancelRequest();
    void Request();
};

class CExoResMan {
public:
    int Release(CResNCS* pRes);
    CResNCS* GetResObject(const CResRef& cResRef, uint16_t nResType);
    void SetResObject(const CResRef& cResRef, uint16_t nResType, CResNCS* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperNCS {
public:
    unsigned char m_pad00[0x04];
    int m_bAutoRequest;
    CResNCS* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bSetAutoRequest);
};

void CResHelperNCS::SetResRef(const CResRef& cResRef, int bSetAutoRequest) {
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

    CResNCS* pRes = g_pExoResMan->GetResObject(cResRef, 0x7da);
    if (pRes == 0) {
        pRes = new CResNCS();
        g_pExoResMan->SetResObject(cResRef, 0x7da, pRes);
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
