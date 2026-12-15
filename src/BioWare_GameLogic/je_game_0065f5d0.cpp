// Function: je_game_0065f5d0
// Address:  0x0065f5d0 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:39:08.641Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f5d0
/*
 * Notes:
 * CResHelperRimData::SetResRef rebinds a resource helper to a new resource reference of type 0xBD4 (3028), releasing any previously bound resource object, looking up or allocating a CResRimData instance via CExoResMan, and optionally requesting it.
 * 
 * Parameters & Layout:
 * - `__thiscall` method taking `(const CResRef& cResRef, int bSetAutoRequest)` (`ret 0x8`).
 * - `CResHelperRimData` layout:
 *   - +0x00: vtable pointer
 *   - +0x04: `int m_bAutoRequest`
 *   - +0x08: `CRes* m_pRes`
 *   - +0x0C: `CResRef m_cResRef` (16-byte `char[16]`)
 * - `CResRimData` derives from `CRes` (virtual deleting destructor at vtable slot 0) with size 0x34 (52 bytes).
 * - Global `CExoResMan* g_pExoResMan` manages resource registration, lookup, and lifetime.
 * 
 * Algorithm & Side Effects:
 * - Early-returns if `cResRef == m_cResRef`.
 * - If `m_pRes != NULL` and `m_cResRef != ""`, cancels any active request when `m_bAutoRequest` is set, then calls `g_pExoResMan->ReleaseResObjectIfNotUsed(m_pRes)`. If no longer referenced (returns 0), deletes `m_pRes` via its virtual deleting destructor and clears `m_pRes = NULL`.
 * - If `cResRef == ""`, sets `m_pRes = NULL`, assigns `m_cResRef = ""`, and returns.
 * - Calls `g_pExoResMan->GetResObject(cResRef, 0xBD4)`. On cache miss, allocates `new CResRimData()` (0x34 bytes, EH-guarded constructor), registers it via `SetResObject(cResRef, 0xBD4, pRes)`, and returns early if allocation failed.
 * - Stores `m_pRes = pRes`; if `bSetAutoRequest` is non-zero, sets `m_bAutoRequest = 1` and calls `pRes->Request()`. Finally assigns `m_cResRef = cResRef`.
 * 
 * Compiler Codegen Notes:
 * - Value-returning `CResRef::operator=(const char*)` and `CResRef::operator=(const CResRef&)` allocate two hidden sret temporaries in the 0x24-byte stack frame without `/GS` cookies since no named local `CResRef` is declared.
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

class CResRimData : public CRes {
public:
    unsigned char m_pad04[0x34 - 0x4];
    CResRimData();
};

class CExoResMan {
public:
    int ReleaseResObjectIfNotUsed(CRes* pRes);
    CRes* GetResObject(const CResRef& cResRef, unsigned short nType);
    void SetResObject(const CResRef& cResRef, unsigned short nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperRimData {
public:
    virtual void OnResourceServiced();
    int m_bAutoRequest;
    CRes* m_pRes;
    CResRef m_cResRef;

    void SetResRef(const CResRef& cResRef, int bSetAutoRequest);
};

void CResHelperRimData::SetResRef(const CResRef& cResRef, int bSetAutoRequest) {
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

    CRes* pRes = g_pExoResMan->GetResObject(cResRef, 0xbd4);
    if (!pRes) {
        pRes = new CResRimData();
        g_pExoResMan->SetResObject(cResRef, 0xbd4, pRes);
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
